#if !defined(__AGENT_H__)
#define __AGENT_H__

#include "graphics.h"
#include "mafs.h"

//Moves = ActionSet
#define ActionSet Move

//Epsilon
#define EPSILON_START  1.0f
#define EPSILON_MIN    0.05f
#define EPSILON_DECAY  0.995f

float epsilon = EPSILON_START;
/*
The amount of agents for each run.
*/
#define AGENT_COUNT 10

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
} Experience;

typedef struct
{
    /* data */
} DQN;



#define RB_BATCH_SIZE 16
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

AgentState GetAgentState(Agent * agent)
{
    //TODO complete GetAgentState
    AgentState state;

    state.agent_pos = *agent;
    
    /*
    int goal_pos_x;
    int goal_pos_y;

    float obj_dist_north;
    float obj_dist_south;
    float obj_dist_east;
    float obj_dist_west;
    */

    return state;
}

ActionSet RandomMove()
{
    //TODO maybe make it a macro
    return GetRandomValue(0, MOVE_LENGTH - 1);
}

ActionSet DQN_Predict(AgentState * state)
{
    //TODO DQN_Predict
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
    float R_progress, R_goal, R_obstacle, R_step;
    
    float new_dist = GridDistance(&current_state->agent_pos, &current_state->goal_pos);
    R_progress = new_dist - GridDistance(&previous_state->agent_pos, &previous_state->goal_pos);

    R_goal = 100.f * (new_dist == 0.f);
    //TODO CalculateReward obstacle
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

void ConvertState(AgentState * state_struct, float state_vector[STATE_SIZE])
{
    //Normalized
    state_vector[0] = (float)state_struct->agent_pos.x / (float) GRID_LENGTH;
    state_vector[1] = (float)state_struct->agent_pos.y / (float) GRID_LENGTH;
    state_vector[2] = (float)state_struct->goal_pos.x / (float) GRID_LENGTH;
    state_vector[3] = (float)state_struct->goal_pos.y / (float) GRID_LENGTH;
    state_vector[4] = state_struct->obj_dist_north;
    state_vector[5] = state_struct->obj_dist_south;
    state_vector[6] = state_struct->obj_dist_east;
    state_vector[7] = state_struct->obj_dist_west;
}

/*
r
*/
Experience SampleTickAgent(Agent * agent)
{
    ///TODO define epsilon somewhere
    AgentState current_state = GetAgentState(agent);

    ActionSet action;

    if(ranf() < epsilon)
    {
        action = RandomMove();
    } else
    {
        action = DQN_Predict(&current_state);
    }
    
    //TODO maybe check if it is valid?
    MoveAgent(agent, action);

    AgentState after_action_state = GetAgentState(agent);

    float reward = CalculateReward(&current_state, &after_action_state);
    //TODO check if is done.

    Experience exp;
    ConvertState(&current_state, exp.init_state);
    ConvertState(&after_action_state, exp.after_state);
    exp.reward = reward;
    exp.taken_action = action;

    return exp;
}

//DEEP Q LEARNING


#endif // __AGENT_H__
