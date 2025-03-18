// EPQNeuralNetwork.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "NN.h"

int main()
{
    NN nn = NN(2, 2, 1, 1);
    std::cout << "Before Learn\n";
    
    float* output = nn.Forward(new float[2] { 1.0f, 1.0f }, 0.0f);
    for (int i = 0; i < 1; i++) {
        std::cout << output[i] << "\n";
    }
    nn.Save("beforelearnin.txt");

    std::cout << "Learning\n";
    float lrate = 1.0f;
    float drate = 0.9999f;
    float a, b;
    nn.SaveNeuron("Nbstate.txt");
    std::cout << nn.Update(lrate, new float[1] {2.0f}) << "\n";
    for (int e = 0; e < 10000; e++) {
        a = static_cast<float>(std::rand()) / RAND_MAX * 2.0;
        b = static_cast<float>(std::rand()) / RAND_MAX * 2.0;
        cout << a << ":" << b << endl;
        lrate *= drate;
        output = nn.Forward(new float[2] { a, b }, lrate / 2);
        std::cout << "error:"<< nn.Update(lrate, new float[1] {a + b}) << "\n";
    }

    std::cout << "After Learn\n";
    nn.SaveNeuron("Nbfstate.txt");
    output = nn.Forward(new float[2] { 1.5f, 1.5f }, 0.0f);
    for (int i = 0; i < 1; i++) {
        std::cout << output[i] << "\n";
    }
    output = nn.Forward(new float[2] { 1.0f, 1.5f }, 0.0f);
    for (int i = 0; i < 1; i++) {
        std::cout << output[i] << "\n";
    }
    output = nn.Forward(new float[2] { 1.0f, 1.0f }, 0.0f);
    for (int i = 0; i < 1; i++) {
        std::cout << output[i] << "\n";
    }
    nn.SaveNeuron("Nstate.txt");
    nn.Save("afterlearnin.txt");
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
