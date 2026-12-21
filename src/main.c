
#include <raylib.h>
#include "graphics.h"
#include "agent.h"

#define MAX_STEPS_PER_GENERATION 2500

unsigned int steps = 0u;
unsigned int generations = 0u;
int WindowSize = 32 * 20;

bool SEED_MODE_ACTIVE = false;
unsigned int SELECTED_SEED;

#define AGENT_AMOUNT 5
Agent agents[AGENT_AMOUNT];

void DrawTelemetry()
{
    DrawText(
        TextFormat("Steps: %d", steps),
        WindowSize,
        0,
        16,
        WHITE
    );

    DrawText(
        TextFormat("Generations: %d", generations),
        WindowSize,
        16,
        8,
        WHITE
    );

    //TODO Draw Episodes
    //DrawText(
    //    TextFormat("Episodes: %d", episodes),
    //    WindowSize,
    //    16,
    //    16,
    //    WHITE
    //);
}

void UpdateSimulation()
{
    steps ++;
    //temp
    if(steps == MAX_STEPS_PER_GENERATION)
    {
        RestartSimulation();
        steps = 0u;
        generations ++;
        agent = AgentStartingPosition;
    }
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
    for (int i = 0; i < AGENT_AMOUNT; i++)
    {
        agents[i] = AgentStartingPosition;
    }
    
    while (!WindowShouldClose())
    {
        // Update
        UpdateSimulation();
        //For deubgging
        if(IsKeyPressed(KEY_R))
        {
            RestartSimulation();
            for (int i = 0; i < AGENT_AMOUNT; i++)
            {
                agents[i] = AgentStartingPosition;
            }
        }
        // \Update
        BeginDrawing();
        ClearBackground(BLACK);
        DrawSimulationGrid();
        for (int i = 0; i < AGENT_AMOUNT; i++)
        {
            DrawAgent(&(agents[i]));
        }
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