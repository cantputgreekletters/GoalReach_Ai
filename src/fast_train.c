#include <stdio.h>
#include "graphics.h"
#include "agent.h"

#define MAX_STEPS_PER_GENERATION 2500

#define MAX_STEPS_PER_SECOND 100000
#define MIN_STEPS_PER_SECOND 10

#define STORED_EPISODES_AMOUNT 10000

int stored_episodes[STORED_EPISODES_AMOUNT];

unsigned int steps = 0u;
unsigned int episodes = 1u;

unsigned int steps_PS = MIN_STEPS_PER_SECOND;



int WindowSize = 32 * 20;

bool DRAW_WEIGHTS = true;
bool DRAW_TELEMETRY = true;

/*
Ends the episode.
*/
void RestartEnvironment()
{
    stored_episodes[episodes - 1] = steps;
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
        if(episodes % 100 == 0) printf("Episode: %d\n", episodes);
        
        APP_FLAG_ARRAY[APP_FLAG_SIM_TERMINAL] = false;
    }
}
void Mainloop()
{
    InitSimulation();
    for (int i = 0; i < AGENT_COUNT; i++)
    {
        agents[i] = AgentStartingPosition;
    }
    
    while (episodes < STORED_EPISODES_AMOUNT)
    {
        UpdateSimulation();
        UpdateFlags();
    }
}


void SaveEpisodes()
{
    char *buffer = MemAlloc(STORED_EPISODES_AMOUNT * 16 + 1);

    if (buffer == NULL) return;

    int offset = 0;

    for (int i = 0; i < STORED_EPISODES_AMOUNT; i++)
    {
        offset += sprintf(
            buffer + offset,
            "%d\n",
            stored_episodes[i]
        );
    }

    buffer[offset] = '\0';

    SaveFileText("episodes.txt", buffer);

    MemFree(buffer);
}

void SaveWeights()
{
    char *buffer = MemAlloc((NN_WEIGHTS_AMOUNT + NN_BIASES_AMOUNT) * 16 + 1);

    if (buffer == NULL) return;

    int offset = 0;

    for (int i = 0; i < NN_WEIGHTS_AMOUNT; i++)
    {
        offset += sprintf(
            buffer + offset,
            "%f\n",
            Online_NN.weights[i]
        );
    }
    for (int i = 0; i < NN_BIASES_AMOUNT; i++)
    {
        offset += sprintf(
            buffer + offset,
            "%f\n",
            Online_NN.biases[i]
        );
    }

    buffer[offset] = '\0';

    SaveFileText("weights.txt", buffer);

    MemFree(buffer);
}

int main(int argc, char * argv[])
{
    ParseArgs(argc, argv);
    InitWeightsEmpty();
    Mainloop();
    SaveEpisodes();
    SaveWeights();
    return 0;
}