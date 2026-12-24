
#include <raylib.h>
#include "graphics.h"
#include "agent.h"

#define MAX_STEPS_PER_GENERATION 2500

#define MAX_STEPS_PER_SECOND 100000
#define MIN_STEPS_PER_SECOND 10

unsigned int steps = 0u;
unsigned int episodes = 1u;

unsigned int steps_PS = MIN_STEPS_PER_SECOND;

int WindowSize = 32 * 20;

bool READ_WEIGHTS_MODE = false;

bool DRAW_WEIGHTS = true;
bool DRAW_TELEMETRY = true;



void DrawTelemetry()
{
    if(! DRAW_TELEMETRY) return;
    DrawText(
        TextFormat("Steps: %d", steps),
        WindowSize,
        0,
        16,
        WHITE
    );

    DrawText(
        TextFormat("Episodes: %d", episodes),
        WindowSize,
        16,
        8,
        WHITE
    );

    if(! DRAW_WEIGHTS) return;
    
    const int weights_window_x = WindowSize + 100;
    for (int i = 0; i < NN_WEIGHTS_AMOUNT; i++)
    {
        DrawText(
            TextFormat("w[%d]: %.2f", i, Online_NN.weights[i]),
            weights_window_x,
            i * 16,
            8,
            WHITE
        );    
    }
    for (int i = 0; i < NN_BIASES_AMOUNT; i++)
    {
        DrawText(
            TextFormat("b[%d]: %.2f", i, Online_NN.biases[i]),
            weights_window_x + 50,
            i * 16,
            8,
            WHITE
        );    
    }
    
}

/*
Ends the episode.
*/
void RestartEnvironment()
{
    steps = 0u;
    episodes ++;
    RestartSimulation();
    UpdateEpsilon();
    UpdateTarget();

    for (int i = 0; i < AGENT_COUNT; i++)
    {
        agents[i] = AgentStartingPosition;
    }
}

void UpdateSimulation()
{
    steps ++;
    if(steps == MAX_STEPS_PER_GENERATION - 1)
    {
        APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL] = true;
    }
    UpdateAgents();
    TrainDQN();
}

void UpdateFlags()
{
    if(APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL])
    {
        RestartEnvironment();
        APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL] = false;
    }
}

void UpdateInput()
{
    //For deubgging
    if(IsKeyPressed(KEY_R))
    {
        RestartSimulation();
        for (int i = 0; i < AGENT_COUNT; i++)
        {
            agents[i] = AgentStartingPosition;
        }
    }
    if(IsKeyPressed(KEY_EQUAL))
    {
        steps_PS += 10;
        steps %= MAX_STEPS_PER_SECOND;
    }
    if(IsKeyPressed(KEY_MINUS))
    {
        steps_PS -= 10;
        steps_PS %= MIN_STEPS_PER_SECOND;
    }
    if(IsKeyPressed(KEY_M))
    {
        steps_PS = MAX_STEPS_PER_SECOND;
    }
    if(IsKeyPressed(KEY_N))
    {
        steps_PS = MIN_STEPS_PER_SECOND;
    }
    if(IsKeyPressed(KEY_T))
    {
        DRAW_TELEMETRY = !DRAW_TELEMETRY;
    }
    if(IsKeyPressed(KEY_W))
    {
        DRAW_WEIGHTS = !DRAW_WEIGHTS;
    }
}

void Mainloop()
{
    InitWindow(WindowSize + 200, WindowSize, "Test");
    InitSimulation();
    for (int i = 0; i < AGENT_COUNT; i++)
    {
        agents[i] = AgentStartingPosition;
    }
    
    float accumulator = 0.0f;
    while (!WindowShouldClose())
    {
        accumulator += GetFrameTime();
        float step_time = 1.0f / (float)steps_PS;
        // Update
        if(accumulator >= step_time)
        {
            UpdateSimulation();
            UpdateFlags();
            accumulator -= step_time;
        }
        UpdateInput();
        // \Update
        BeginDrawing();
        ClearBackground(BLACK);
        DrawSimulationGrid();
        for (int i = 0; i < AGENT_COUNT; i++)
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
    int idx = 1;
    while (idx < argc)
    {
        if(TextIsEqual(TextToLower(argv[idx]), "-l"))
        {
            READ_WEIGHTS_MODE = true;
        }
        idx++;
    }
    
}

void LoadWeights()
{
    if (!FileExists("weights.txt"))
    {
        TraceLog(LOG_WARNING, "Could not find weights.txt");
        InitWeightsEmpty();
        return;
    }

    char *contents = LoadFileText("weights.txt");

    if (! contents)
    {
        TraceLog(LOG_WARNING, "Could not load weights.txt");
        InitWeightsEmpty();
        return;
    }

    int offset = 0;
    int end;

    // Load weights
    for (int i = 0; i < NN_WEIGHTS_AMOUNT; i++)
    {
        end = TextFindIndex(contents + offset, "\n");

        if (end < 0) goto load_failed;

        contents[offset + end] = '\0';

        Online_NN.weights[i] = TextToFloat(contents + offset);

        offset += end + 1;
    }

    // Load biases
    for (int i = 0; i < NN_BIASES_AMOUNT; i++)
    {
        end = TextFindIndex(contents + offset, "\n");

        if (end < 0) goto load_failed;

        contents[offset + end] = '\0';

        Online_NN.biases[i] = TextToFloat(contents + offset);

        offset += end + 1;
    }

    UpdateTarget();

    TraceLog(LOG_INFO, "Weights successfully loaded");

    UnloadFileText(contents);
    return;

load_failed:
    TraceLog(LOG_WARNING, "Invalid weights file");
    UnloadFileText(contents);
    InitWeightsEmpty();
}

int main(int argc, char * argv[])
{
    ParseArgs(argc, argv);
    if(READ_WEIGHTS_MODE)
    {
        LoadWeights();
        epsilon = 0.0f;
        UpdateEpsilon();
    } else {
        InitWeightsEmpty();
    }
    Mainloop();
    //TODO on exit save steps per episode.
    return 0;
}