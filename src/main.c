
#include <raylib.h>
#include "graphics.h"

int steps = 0;
int WindowSize = 32 * 20;

bool SEED_MODE_ACTIVE = false;
unsigned int SELECTED_SEED;

void DrawTelemetry()
{
    DrawText(
        TextFormat("Steps: %d", steps),
        WindowSize,
        0,
        16,
        WHITE
    );
}

void Mainloop()
{
    InitWindow(WindowSize + 100, WindowSize, "Test");
    if(SEED_MODE_ACTIVE) 
    {
        SetRandomSeed(SELECTED_SEED);
        TraceLog(LOG_INFO, "Selected seed: %d", SELECTED_SEED);
    }
    InitSimulation();
    Player player;
    player = PlayerStartingPosition;
    while (!WindowShouldClose())
    {
        //Update
        steps ++;
        if(IsKeyPressed(KEY_R))
        {
            RestartSimulation();
            player = PlayerStartingPosition;
        }
        //
        BeginDrawing();
        ClearBackground(BLACK);
        DrawSimulationGrid();
        DrawPlayer(&player);
        DrawTelemetry();
        EndDrawing();
    }
    CloseWindow();
}
/*
    Arguments format is "-A parameter"
    -S is for setting seed
*/
void ParseArgs(int argc, char * argv[])
{
    if(argc <= 1) return;
    unsigned int idx = 1;
    while (idx < argc)
    {
        if(TextIsEqual(TextToLower(argv[idx]), "-s"))
        {
            idx++;
            if(idx >= argc) continue;
            SEED_MODE_ACTIVE = true;
            SELECTED_SEED = TextToInteger(argv[idx]);
        }
        idx++;
    }
    
}

int main(int argc, char * argv[])
{
    ParseArgs(argc, argv);
    //TEMP
    Mainloop();
    return 0;
}