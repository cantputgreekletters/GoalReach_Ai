#if !defined(__MAFS_H__)
#define __MAFS_H__

#include <raylib.h>

#define NN_LAYER_SIZE 32

// 8 * 4 + 4 * 4

#define NN_INPUT_SIZE 8
#define NN_OUTPUT_SIZE 4
#define NN_WEIGHTS_AMOUNT NN_INPUT_SIZE * NN_LAYER_SIZE + NN_LAYER_SIZE * NN_OUTPUT_SIZE
#define NN_BIASES_AMOUNT NN_LAYER_SIZE + NN_OUTPUT_SIZE

#define NN_LEARNING_RATE 0.001f

/*
Output: North, South, East, West
*/
typedef struct
{
    float weights[NN_WEIGHTS_AMOUNT];
    float biases[NN_BIASES_AMOUNT];
    float hidden[NN_LAYER_SIZE];
    float output[NN_OUTPUT_SIZE];

}NeuralNetwork;

/*
Applying weights and biases.
*/
void ForewardNN(NeuralNetwork * NN, float input[NN_INPUT_SIZE])
{
    //Returns the output
    int weightIndex = 0;

    // Input -> Hidden
    for (int i = 0; i < NN_LAYER_SIZE; i++)
    {
        float sum = NN->biases[i];

        for (int j = 0; j < NN_INPUT_SIZE; j++)
        {
            sum += input[j] * NN->weights[weightIndex++];
        }

        NN->hidden[i] = (sum > 0.0f) ? sum : 0.0f;;
    }

    // Hidden -> Output
    for (int i = 0; i < NN_OUTPUT_SIZE; i++)
    {
        float sum = NN->biases[NN_LAYER_SIZE + i];

        for (int j = 0; j < NN_LAYER_SIZE; j++)
        {
            int index = NN_INPUT_SIZE * NN_LAYER_SIZE +
                        i * NN_LAYER_SIZE + j;

            sum += NN->hidden[j] * NN->weights[index];
        }

        NN->output[i] = sum;
    }
}


void BackwardDQN(NeuralNetwork *NN, float input[NN_INPUT_SIZE], int action_idx, float target)
{
    float outputError[NN_OUTPUT_SIZE];
    float hiddenError[NN_LAYER_SIZE];

    // Calculate output errors.
    // Linear output activation derivative = 1.

    for (int i = 0; i < NN_OUTPUT_SIZE; i++)
    {
        outputError[i] = 0.0f;
    }

    outputError[action_idx] =
        target - NN->output[action_idx];

    // Calculate hidden errors.
    // Do this BEFORE updating output weights!

    for (int i = 0; i < NN_LAYER_SIZE; i++)
    {
        float error = 0.0f;

        for (int j = 0; j < NN_OUTPUT_SIZE; j++)
        {
            int index = NN_INPUT_SIZE * NN_LAYER_SIZE
                      + j * NN_LAYER_SIZE + i;

            error += outputError[j] * NN->weights[index];
        }

        hiddenError[i] = error * (NN->hidden[i] > 0.0f ? 1.0f : 0.0f);
    }

    // Update output weights and biases.

    for (int i = 0; i < NN_OUTPUT_SIZE; i++)
    {
        for (int j = 0; j < NN_LAYER_SIZE; j++)
        {
            int index = NN_INPUT_SIZE * NN_LAYER_SIZE
                      + i * NN_LAYER_SIZE + j;
            
            // negative (for gradient descent) of derivative of loss function.
            NN->weights[index] +=
                NN_LEARNING_RATE *
                outputError[i] *
                NN->hidden[j];
        }

        NN->biases[NN_LAYER_SIZE + i] +=
            NN_LEARNING_RATE * outputError[i];
    }

    // Update hidden layer weights and biases.

    for (int i = 0; i < NN_LAYER_SIZE; i++)
    {
        for (int j = 0; j < NN_INPUT_SIZE; j++)
        {
            int index = i * NN_INPUT_SIZE + j;

            NN->weights[index] +=
                NN_LEARNING_RATE *
                hiddenError[i] *
                input[j];
        }

        NN->biases[i] +=
            NN_LEARNING_RATE * hiddenError[i];
    }
}

float ranf()
{
    return
    (float)GetRandomValue(0, __INT_MAX__) / (float)__INT_MAX__;
}

/*
Result in [-1, 1].
*/
float ranfc()
{
    return ((float)GetRandomValue(0, 10000) / 5000.0f) - 1.0f;
}

#endif // __MAFS_H__
