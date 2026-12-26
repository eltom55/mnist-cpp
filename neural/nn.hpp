#pragma once
#include "../matrix/matrix.hpp"

class NeuralNetwork {
public:
    NeuralNetwork(int input, int hidden, int output, double learningRate);

    Matrix predict(const Matrix& input);
    void train(const Matrix& input, const Matrix& target);

private:
    Matrix hiddenWeights;
    Matrix outputWeights;
    double learningRate;
};
