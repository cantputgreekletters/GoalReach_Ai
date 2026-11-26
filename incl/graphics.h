#ifndef __GRAPHICS_H__ 
#define __GRAPHICS_H__

#include <raylib.h>

#define GRID_SIZE 20
#define GRID_LENGTH 32

#define OBSTACLE_COUNTER 32

#define Player GridCoords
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

GridCoords PlayerStartingPosition;

typedef enum {
    MOVE_NONE,
    MOVE_NORTH,
    MOVE_SOUTH,
    MOVE_EAST,
    MOVE_WEST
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
    DrawCircle(
        player->x * GRID_SIZE + GRID_SIZE / 2, 
        player->y * GRID_SIZE + GRID_SIZE / 2, 
        GRID_SIZE / 2, BLUE);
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

void InitPlayerStartPosition()
{
    PlayerStartingPosition.y = GRID_LENGTH - 1;
    PlayerStartingPosition.x = GetRandomValue(0, GRID_LENGTH - 1);
}

void InitSimulation()
{
    InitPlayerStartPosition();
    SIMULATION_MAP[0][GetRandomValue(0, GRID_LENGTH - 1)] = MAP_OBJECT_GOAL;
    GenerateObstacles();
}

void RestartSimulation()
{
    ClearSimulationMap();
    InitSimulation();
}

/*
Returns true if it could make the move and false if it could not.
*/
bool MovePlayer(Player * player, Move move)
{
    //Not possible moves (going out of bounds)
    if
    (
        (player->x == GRID_LENGTH - 1 && move == MOVE_EAST)
        ||
        (player->x == 0 && move == MOVE_WEST)
        ||
        (player->y == GRID_LENGTH - 1 && move == MOVE_SOUTH)
        ||
        (player->y == 0 && move == MOVE_NORTH)
    )
    {
        return false;
    }

    //TODO add a check if there is an obstacle on the map.

    switch (move)
    {
    case MOVE_NORTH:
        player->y -= 1;
        break;
    case MOVE_SOUTH:
        player->y += 1;
        break;
    case MOVE_WEST:
        player->x -= 1;
        break;
    case MOVE_EAST:
        player->x += 1;
        break;
    default:
        break;
    }

    return true;
}

#endif // __GRAPHICS_H__