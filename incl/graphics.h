#ifndef __GRAPHICS_H__ 
#define __GRAPHICS_H__

#include <raylib.h>
#include <raymath.h>

#define GRID_SIZE 20
#define GRID_LENGTH 32

#define OBSTACLE_COUNTER 32

#define Agent GridCoords
#define AgentColor BLUE



typedef enum {
    MAP_OBJECT_NULL,
    MAP_OBJECT_GOAL,
    MAP_OBJECT_OBSTACLE,
    MAP_OBJECT_LENGTH
} MAP_OBJECT;

MAP_OBJECT SIMULATION_MAP[GRID_LENGTH][GRID_LENGTH] = {MAP_OBJECT_NULL};

typedef struct
{
    unsigned int x;
    unsigned int y;
} GridCoords;
GridCoords GoalPos;

typedef enum {
    MOVE_NONE,
    MOVE_NORTH,
    MOVE_SOUTH,
    MOVE_EAST,
    MOVE_WEST,
    MOVE_LENGTH
} Move;

Color MapObjectColor(MAP_OBJECT obj)
{
    Color clr;
    switch (obj)
    {
    case MAP_OBJECT_GOAL:
        clr = RED;
        break;
    case MAP_OBJECT_OBSTACLE:
        clr = WHITE;
        break;
    case MAP_OBJECT_LENGTH:
    case MAP_OBJECT_NULL:
        clr = GREEN; //for debugging reasons.
        break;
    }

    return clr;
}

float GridDistance(GridCoords * from, GridCoords * to)
{
    float l = powf((float)from->x - (float)to->x, 2);
    float r = powf((float)from->y - (float)to->y, 2);
    return sqrtf(l + r);
}

Vector2 GridToGlobalCentered(unsigned int x, unsigned int y)
{ 
    //Adding /2 centers the coords
    return (Vector2)
    {
        (float)x * GRID_SIZE + GRID_SIZE / 2, 
        (float)y * GRID_SIZE + GRID_SIZE / 2
    };
}

Vector2 GridToGlobal(unsigned int x, unsigned int y)
{ 
    return (Vector2)
    {
        (float)x * GRID_SIZE, 
        (float)y * GRID_SIZE
    };
}


GridCoords GlobalToGrid(Vector2 pos)
{
    return (GridCoords)
    {
        pos.x / GRID_SIZE,
        pos.y / GRID_SIZE
    };
}

void Draw2DGrid(Color clr)
{
    //rows
    for (unsigned int i = 0; i < GRID_LENGTH; i++)
    {
        DrawLine(
            0,
            i * GRID_SIZE,
            GRID_SIZE * GRID_LENGTH,
            i * GRID_SIZE,
            clr
        );
    }
    
    //colls
    for (unsigned int i = 0; i < GRID_LENGTH; i++)
    {
        DrawLine(
            i * GRID_SIZE,
            0,
            i * GRID_SIZE,
            GRID_SIZE * GRID_LENGTH,
            clr
        );
    }
    
}

void DrawSimulationGrid()
{
    Draw2DGrid(GREEN);
    MAP_OBJECT current_obj;
    Color clr;
    for (unsigned int i = 0; i < GRID_LENGTH; i++)
    {
        for (unsigned int j = 0; j < GRID_LENGTH; j++)
        {
            current_obj = SIMULATION_MAP[i][j];
            if(current_obj == MAP_OBJECT_NULL) continue;
            clr = MapObjectColor(current_obj);

            DrawRectangleV(
                GridToGlobal(j, i),
                (Vector2){GRID_SIZE, GRID_SIZE},
                clr
            );
        }
        
    }
}


void ClearSimulationMap()
{
    for (unsigned int i = 0; i < GRID_LENGTH; i++)
    {
        for (unsigned int j = 0; j < GRID_LENGTH; j++)
        {
            SIMULATION_MAP[i][j] = MAP_OBJECT_NULL;
        }
    }
    
}

void GenerateObstacles()
{
    unsigned int counter = 0u;
    unsigned int x,y;
    while (counter < OBSTACLE_COUNTER)
    {
        // n in [1, G_L - 2] so the first last rows are completely free so the player and goal can be placed easily.
        x = GetRandomValue(1, GRID_LENGTH - 2);
        y = GetRandomValue(1, GRID_LENGTH - 2);

        if(SIMULATION_MAP[y][x] != MAP_OBJECT_NULL) continue;
        SIMULATION_MAP[y][x] = MAP_OBJECT_OBSTACLE;
        counter ++;
    }
    
}

//Foreward declaration.
void InitAgentStartPosition();

void InitSimulation()
{
    InitAgentStartPosition();
    int ran_x = GetRandomValue(0, GRID_LENGTH - 1);
    SIMULATION_MAP[0][ran_x] = MAP_OBJECT_GOAL;
    GoalPos.y = 0u;
    GoalPos.x = (unsigned int)ran_x;
    GenerateObstacles();
}

/*
Clears/restarts the:
- simulation map.
- agent position.
- obstacles.
- goal position.
*/
void RestartSimulation()
{
    ClearSimulationMap();
    InitSimulation();
}

#endif // __GRAPHICS_H__