// EPQNeuralNetwork.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "NN.h"

int main()
{
    std::cout << "Hello World!\n";
    NN nn = NN(4, 8, 2, 2);
    NN nn2 = NN(4, 8, 2, 2);
    for (int l = 0; l < 1; l++) {
        float* output = nn.Forward(new float[4] { 2.0f, 3.0f, 2.0f, 1.0f }, 0.0f);
        for (int i = 0; i < 2; i++) {
            std::cout << output[i] << "\n";
        }
    }
    for (int l = 0; l < 1; l++) {
        float* output = nn2.Forward(new float[4] { 2.0f, 3.0f, 2.0f, 1.0f }, 0.0f);
        for (int i = 0; i < 2; i++) {
            std::cout << output[i] << "\n";
        }
    }
    nn.Save("nnbefore.txt");
    nn2.Load("nnbefore.txt");
    for (int l = 0; l < 1; l++) {
        float* output = nn2.Forward(new float[4] { 2.0f, 3.0f, 2.0f, 1.0f }, 0.0f);
        for (int i = 0; i < 2; i++) {
            std::cout << output[i] << "\n";
        }
    }
    nn2.Save("nnafter.txt");
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
