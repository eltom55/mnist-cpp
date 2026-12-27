#include "ops.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

Matrix add(const Matrix& a, const Matrix& b)
{
    if(a.getRows() != b.getRows() || a.getCols() != b.getCols())
    {
        throw invalid_argument("add: sizes must match");
    }

    int rows = a.getRows();
    int cols = a.getCols();
    Matrix result(rows, cols);

    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            result.at(i, j) = a.at(i, j) + b.at(i, j); 
        }
    }

    return result;
}

Matrix subtract(const Matrix& a, const Matrix& b)
{
    if(a.getRows() != b.getRows() || a.getCols() != b.getCols())
    {
        throw invalid_argument("subtract: sizes must match");
    }

    int rows = a.getRows();
    int cols = a.getCols();
    Matrix result(rows, cols);

    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            result.at(i, j) = a.at(i, j) - b.at(i, j); 
        }
    }

    return result;
}

Matrix multiply(const Matrix& a, const Matrix& b)
{
    if(a.getRows() != b.getRows() || a.getCols() != b.getCols())
    {
        throw invalid_argument("Multiplication: sizes must match");
    }

    int rows = a.getRows();
    int cols = a.getCols();
    Matrix result(rows, cols);

    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            result.at(i, j) = a.at(i, j) * b.at(i, j); 
        }
    }

    return result;
}

Matrix dot(const Matrix& a, const Matrix& b)
{
    if(a.getCols() != b.getRows())
    {
        throw invalid_argument("Dot: sizes must match");
    }

    int rows = a.getRows();
    int cols = b.getCols();
    int sum = 0;

    Matrix result(rows,cols);





}
