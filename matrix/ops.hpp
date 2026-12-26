#pragma once
#include "matrix.hpp"

Matrix add(const Matrix& a, const Matrix& b);
Matrix subtract(const Matrix& a, const Matrix& b);
Matrix multiply(const Matrix& a, const Matrix& b);
Matrix dot(const Matrix& a, const Matrix& b);
Matrix transpose(const Matrix& m);
