#if !defined(__AGENT_H__)
#define __AGENT_H__

#include "graphics.h"
#include "mafs.h"
#include "flags.h"

//NN
static NeuralNetwork Online_NN;
static NeuralNetwork Target_NN;

//Moves = ActionSet
#define ActionSet Move

//Epsilon
#define EPSILON_START  1.0f
#define EPSILON_MIN    0.05f
#define EPSILON_DECAY  0.995f

float epsilon = EPSILON_START;

#define GAMMA 0.99f

/*
The amount of agents for each run.
*/
#define AGENT_COUNT 10
Agent agents[AGENT_COUNT];

/*
How long a run can last before it is forced to fail (in seconds).
*/
#define RUN_LENGTH 30

#define STATE_SIZE 8
typedef struct
{
    GridCoords agent_pos;
    GridCoords goal_pos;
    
    float obj_dist_north;
    float obj_dist_south;
    float obj_dist_east;
    float obj_dist_west;
} AgentState;

/*
init_state, after_state are vectors.
*/
typedef struct
{
    ActionSet taken_action;
    float init_state[STATE_SIZE];
    float after_state[STATE_SIZE];
    float reward;
    bool done;
} Experience;



#define RB_BATCH_SIZE 32
#define RB_TOTAL_EXP 1000

typedef struct
{
    Experience experiences[RB_TOTAL_EXP];
    int idx;
    int size; 
} ReplayBuffer;

static ReplayBuffer replay_buffer;

void AddToRB(Experience exp)
{
    replay_buffer.experiences[replay_buffer.idx] = exp;

    replay_buffer.idx =
        (replay_buffer.idx + 1) % RB_TOTAL_EXP;

    if (replay_buffer.size < RB_TOTAL_EXP)
        replay_buffer.size++;
}

// Board Interaction

GridCoords AgentStartingPosition;

void DrawAgent(Agent * agent)
{
    DrawCircle(
        agent->x * GRID_SIZE + GRID_SIZE / 2, 
        agent->y * GRID_SIZE + GRID_SIZE / 2, 
        GRID_SIZE / 2, BLUE);
}

void InitAgentStartPosition()
{
    AgentStartingPosition.y = GRID_LENGTH - 1;
    AgentStartingPosition.x = GetRandomValue(0, GRID_LENGTH - 1);
}

/*
Returns true if the move is legal and completes it.
*/
bool MoveAgent(Agent * agent, Move move)
{
    //Not possible moves (going out of bounds)
    if
    (
        (agent->x == GRID_LENGTH - 1 && move == MOVE_EAST)
        ||
        (agent->x == 0 && move == MOVE_WEST)
        ||
        (agent->y == GRID_LENGTH - 1 && move == MOVE_SOUTH)
        ||
        (agent->y == 0 && move == MOVE_NORTH)
    )
    {
        return false;
    }

    GridCoords movement = {.x = 0, .y = 0};

    switch (move)
    {
    case MOVE_NORTH:
        movement.y = -1;
        break;
    case MOVE_SOUTH:
        movement.y = 1;
        break;
    case MOVE_WEST:
        movement.x = -1;
        break;
    case MOVE_EAST:
        movement.x = 1;
        break;
    default:
        break;
    }

    GridCoords NewAgentPos = {
        .x = agent->x + movement.x,
        .y = agent->y + movement.y
    };

    if(SIMULATION_MAP[NewAgentPos.y][NewAgentPos.x] == MAP_OBJECT_OBSTACLE)
    {
        return false;
    }


    agent->x = NewAgentPos.x;
    agent->y = NewAgentPos.y;


    return true;
}

// \Board Interaction

int fetch_distance(Agent * agent_pos, Move direction)
{
    //If no obstacle -> return big distance.
    int dist = GRID_LENGTH;

    if(direction == MOVE_NORTH || direction == MOVE_SOUTH)
    {
        int dir = direction == MOVE_SOUTH? 1 : -1;

        int next_y = agent_pos->y + dir;
        while (next_y >= 0 && next_y < GRID_LENGTH)
        {
            if(SIMULATION_MAP[next_y][agent_pos->x] == MAP_OBJECT_OBSTACLE)
            {
                dist = next_y - agent_pos->y;
                if(dist < 0) dist = -dist;
                break;
            }

            next_y += dir;
        }
    } else if(direction == MOVE_EAST || direction == MOVE_WEST)
    {
        int dir = direction == MOVE_EAST? 1 : -1;

        int next_x = agent_pos->x + dir;
        while (next_x >= 0 && next_x < GRID_LENGTH)
        {
            if(SIMULATION_MAP[agent_pos->y][next_x] == MAP_OBJECT_OBSTACLE)
            {
                dist = next_x - agent_pos->x;
                if(dist < 0) dist = -dist;
                break;
            }
            next_x += dir;
        }
        
    }

    return dist;
}

AgentState GetAgentState(Agent * agent)
{
    AgentState state;

    state.agent_pos = *agent;
    
    state.goal_pos.x = GoalPos.x;
    state.goal_pos.y = GoalPos.y;

    state.obj_dist_east = (float)fetch_distance(agent, MOVE_EAST);
    state.obj_dist_west = (float)fetch_distance(agent, MOVE_WEST);
    state.obj_dist_north = (float)fetch_distance(agent, MOVE_NORTH);
    state.obj_dist_south = (float)fetch_distance(agent, MOVE_SOUTH);

    return state;
}

void ConvertState(AgentState * state_struct, float state_vector[STATE_SIZE])
{
    const float fl_GL = (float)GRID_LENGTH;
    //Normalized
    state_vector[0] = (float)state_struct->agent_pos.x / fl_GL;
    state_vector[1] = (float)state_struct->agent_pos.y / fl_GL;
    state_vector[2] = (float)state_struct->goal_pos.x / fl_GL;
    state_vector[3] = (float)state_struct->goal_pos.y / fl_GL;
    state_vector[4] = state_struct->obj_dist_north / fl_GL;
    state_vector[5] = state_struct->obj_dist_south / fl_GL;
    state_vector[6] = state_struct->obj_dist_east / fl_GL;
    state_vector[7] = state_struct->obj_dist_west / fl_GL;
}

ActionSet RandomMove()
{
    //TODO maybe make it a macro
    return GetRandomValue(1, MOVE_LENGTH - 1);
}

ActionSet DQN_Predict(AgentState * state)
{
    float state_vector[NN_INPUT_SIZE];
    ConvertState(state, state_vector);
    ForewardNN(&Online_NN, state_vector);
    int max_idx = 0;
    for (int i = 1; i < NN_OUTPUT_SIZE; i++)
    {
        if(Online_NN.output[max_idx] < Online_NN.output[i])
        {
            max_idx = i;
        }
    }
    
    return max_idx + 1; // idx = 0 -> MOVE_NONE
}



void TrainDQN()
{
    if (replay_buffer.size < RB_BATCH_SIZE)
        return;

    for (int i = 0; i < RB_BATCH_SIZE; i++)
    {
        // Sample random experience.
        int idx = GetRandomValue(
            0,
            replay_buffer.size - 1
        );

        Experience *exp =
            &replay_buffer.experiences[idx];

        int action_idx = exp->taken_action - 1;

        // Calculate target Q-value.
        float target = exp->reward;

        if (!exp->done)
        {
            ForewardNN(&Target_NN, exp->after_state);

            float max_q = Target_NN.output[0];

            for (int j = 1; j < NN_OUTPUT_SIZE; j++)
            {
                if (Target_NN.output[j] > max_q)
                    max_q = Target_NN.output[j];
            }

            target += GAMMA * max_q;
        }

        // Predict current Q-value.
        ForewardNN(&Online_NN, exp->init_state);

        // Backpropagate.
        BackwardDQN(
            &Online_NN,
            exp->init_state,
            action_idx,
            target
        );
    }
}
/*
Reward = progress + goal + obstacle + step.

progress = new_dist < old_dist (got closer to goal).
goal = I(goal reached) = new_dist = 0.
obstacle = -(penalty term) * minimum(safe distance - distance of each direction).
step = add a penalty for each step (to minimize the steps).
*/
float CalculateReward(AgentState * previous_state, AgentState * current_state)
{
    float R_progress, R_goal, R_obstacle = 0.f, R_step;
    
    float new_dist = GridDistance(&current_state->agent_pos, &current_state->goal_pos);
    
    R_progress = GridDistance(&previous_state->agent_pos, &previous_state->goal_pos) - new_dist;
    R_progress *= 2.f;
    bool is_done = 
    (current_state->agent_pos.x == current_state->goal_pos.x)
    &&
    (current_state->agent_pos.y == current_state->goal_pos.y);
    R_goal = 100.f * is_done;
    if(is_done) APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL] = true;

    const float penalty_obstacle = -1;
    const float safe_dist = 1.5f;
    float min_dist = (float)GRID_LENGTH;
    const float dists[4] = 
    {
        current_state->obj_dist_east,
        current_state->obj_dist_north,
        current_state->obj_dist_south,
        current_state->obj_dist_west
    };
    for (int i = 0; i < 4; i++)
    {
        if(min_dist > dists[i]) min_dist = dists[i];
    }
    const float term = safe_dist - min_dist;
    if(term > 0)
    {
        R_obstacle = penalty_obstacle * term;
    }
    R_step = -1.f;

    return R_progress + R_goal + R_obstacle + R_step;
}

//Updates when an episode finishes.
void UpdateEpsilon()
{
    epsilon *= EPSILON_DECAY;

    if(epsilon < EPSILON_MIN)
    {
        epsilon = EPSILON_MIN;
    }
    
}

void UpdateTarget()
{
    //Weights
    for (int i = 0; i < NN_WEIGHTS_AMOUNT; i++)
    {
        Target_NN.weights[i] = Online_NN.weights[i];
    }
    
    //Biases
    for (int i = 0; i < NN_BIASES_AMOUNT; i++)
    {
        Target_NN.biases[i] = Online_NN.biases[i];
    }
}
/*
r
*/
Experience SampleTickAgent(Agent * agent)
{
    AgentState current_state = GetAgentState(agent);

    ActionSet action;

    if(ranf() < epsilon)
    {
        action = RandomMove();
    } else
    {
        action = DQN_Predict(&current_state);
    }
    
    bool did_move = MoveAgent(agent, action);

    AgentState after_action_state = GetAgentState(agent);

    //Calculating also checks if the sim is over!
    float reward = CalculateReward(&current_state, &after_action_state);
    if(! did_move) reward -= 5.0f;

    Experience exp;
    ConvertState(&current_state, exp.init_state);
    ConvertState(&after_action_state, exp.after_state);
    exp.reward = reward;
    exp.taken_action = action;
    exp.done = after_action_state.agent_pos.x == GoalPos.x && GoalPos.y == after_action_state.agent_pos.y;

    return exp;
}

void UpdateAgents()
{
    for (int i = 0; i < AGENT_COUNT; i++)
    {
        Agent * current_agent = &agents[i];

        Experience agent_exp = SampleTickAgent(current_agent);
        AddToRB(agent_exp);
        if(APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL])
        {
            //Flag will be caught in mainloop.
            return;
        }
    }
    
}

void InitWeightsEmpty()
{
    for (int i = 0; i < NN_WEIGHTS_AMOUNT; i++)
    {
        Online_NN.weights[i] = ranfc() * 0.1f;
    }

    for (int i = 0; i < NN_BIASES_AMOUNT; i++)
    {
        Online_NN.biases[i] = 0.0f;
    }

    UpdateTarget();
}

//DEEP Q LEARNING


#endif // __AGENT_H__
