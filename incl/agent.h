#if !defined(__AGENT_H__)
#define __AGENT_H__

#include "graphics.h"
#include "mafs.h"

//Moves = ActionSet
#define ActionSet Move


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
    int agent_pos_x;
    int agent_pos_y;
    
    int goal_pos_x;
    int goal_pos_y;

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

    //TODO add a check if there is an obstacle on the map.

    switch (move)
    {
    case MOVE_NORTH:
        agent->y -= 1;
        break;
    case MOVE_SOUTH:
        agent->y += 1;
        break;
    case MOVE_WEST:
        agent->x -= 1;
        break;
    case MOVE_EAST:
        agent->x += 1;
        break;
    default:
        break;
    }

    return true;
}

// \Board Interaction

AgentState GetAgentState(Agent * agent)
{
    //TODO complete GetAgentState
    AgentState state;

    state.agent_pos_x = agent->x;
    state.agent_pos_y = agent->y;
    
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

float CalculateReward(AgentState * state)
{
    //TODO CalculateReward
}

void UpdateEpsilon()
{
    //TODO UpdateEpsilon
}

void ConvertState(AgentState state_struct, float state_vector[STATE_SIZE])
{
    //Normalized
    state_vector[0] = (float)state_struct.agent_pos_x / (float) GRID_LENGTH;
    state_vector[1] = (float)state_struct.agent_pos_y / (float) GRID_LENGTH;
    state_vector[2] = (float)state_struct.goal_pos_x / (float) GRID_LENGTH;
    state_vector[3] = (float)state_struct.goal_pos_y / (float) GRID_LENGTH;
    state_vector[4] = state_struct.obj_dist_north;
    state_vector[5] = state_struct.obj_dist_south;
    state_vector[6] = state_struct.obj_dist_east;
    state_vector[7] = state_struct.obj_dist_west;
}

/*

*/
Experience SampleTickAgent(Agent * agent)
{
    ///TODO define epsilon somewhere
    float epsilon;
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

    float reward = CalculateReward(&after_action_state);
    UpdateEpsilon();
    //TODO check if is done.

    //FIXME states as vectors for experiences
    Experience exp;
    //exp.init_state = current_state;
    //exp.after_state = after_action_state;
    exp.reward = reward;
    exp.taken_action = action;

    return exp;
}

//DEEP Q LEARNING


#endif // __AGENT_H__
