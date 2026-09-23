#ifndef __GRAPHICS_H__ 
#define __GRAPHICS_H__

#include <raylib.h>

#define GRID_SIZE 20
#define GRID_LENGTH 32

#define Player Vector2
#define PlayerColor BLUE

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
    }

    return clr;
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

void DrawPlayer(Player * player)
{
    DrawCircle(player->x, player->y, GRID_SIZE / 2, BLUE);
}

void InitSimulation()
{
    for (unsigned int i = 0; i < GRID_LENGTH; i++)
    {
        SIMULATION_MAP[i][i] = MAP_OBJECT_OBSTACLE;
    }
    
    SIMULATION_MAP[3][5] = MAP_OBJECT_GOAL;
}

#endif // __GRAPHICS_H__