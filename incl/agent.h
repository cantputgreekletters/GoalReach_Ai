#if !defined(__AGENT_H__)
#define __AGENT_H__

/*
The amount of agents for each run.
*/
#define AGENT_COUNT 10

/*
How long a run can last before it is forced to fail (in seconds).
*/
#define RUN_LENGTH 30

typedef struct
{
    float agent_pos_x;
    float agent_pos_y;
    
    float goal_pos_x;
    float goal_pos_y;

    float obj_dist_north;
    float obj_dist_south;
    float obj_dist_east;
    float obj_dist_west;
} AgentInputData;

//DEEP Q LEARNING
/*

*/


#endif // __AGENT_H__
