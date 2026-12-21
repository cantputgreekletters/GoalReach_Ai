#if !defined(__MAFS_H__)
#define __MAFS_H__

#include <raylib.h>

#define NN_LAYER_SIZE 3
#define NN_LAYERS 2

// 8 * 3 + 3 * 3 + 3 * 4
#define NN_WEIGHTS_AMOUNT 45
#define NN_BIASES_AMOUNT 

typedef struct
{
    float weights[NN_WEIGHTS_AMOUNT];
    float biases[NN_BIASES_AMOUNT];

}NeuralNetwork;

void ActivateNN(NeuralNetwork * NN, float buffer[4])
{
    //Returns the output
    //TODO ActivateNN
}

void ForewardNN(NeuralNetwork * NN)
{
    //TODO ForewardNN
}

void BackwardNN(NeuralNetwork * NN)
{
    //TODO BackwardNN
}

float ranf()
{
    return
    (float)GetRandomValue(0, __INT_MAX__) / (float)__INT_MAX__;
}

#endif // __MAFS_H__
