#pragma once
#include "matrix/matrix.hpp"

// The C++ version of neural/activations.h.
double sigmoid(double z);
Matrix sigmoid_prime(const Matrix& a);     // slope, given the OUTPUT a = sigmoid(z)
Matrix softmax(const Matrix& scores);      // all elements together sum to 1
