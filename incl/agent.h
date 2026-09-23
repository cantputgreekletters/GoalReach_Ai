#if !defined(__AGENT_H__)
#define __AGENT_H__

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


#endif // __AGENT_H__
