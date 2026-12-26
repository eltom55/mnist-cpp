#pragma once
#include "matrix/matrix.hpp"

// The C++ version of matrix/ops.h. Wrong shapes throw std::invalid_argument.
Matrix operator+(const Matrix& a, const Matrix& b);   // add
Matrix operator-(const Matrix& a, const Matrix& b);   // subtract
Matrix operator*(double n, const Matrix& m);          // scale
Matrix multiply(const Matrix& a, const Matrix& b);    // element by element
Matrix dot(const Matrix& a, const Matrix& b);         // matrix product
Matrix transpose(const Matrix& m);

// Calls f on every element. A template, so its body belongs in this header.
template <typename F>
Matrix apply(const Matrix& m, F f);                   // ticket 3
