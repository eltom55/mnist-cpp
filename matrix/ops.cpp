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
    double sum = 0.0;

    Matrix result(rows,cols);

    for(int i = 0; i < result.getRows(); i++)
    {
        for(int j = 0; j <result.getCols(); j++)
        {
            for(int k = 0; k < a.getCols(); k++ )
            {
                sum += a.at(i,k) * b.at(k,j);
            }
            result.at(i,j) = sum;
            sum = 0;
        }
    }

    return result;

}

Matrix transpose(const Matrix& m)
{
    int new_row = m.getCols();
    int new_col = m.getRows();

    Matrix trans_matrix(new_row, new_col);

    for(int i = 0; i < new_row; i++)
    {
        for(int j = 0; j < new_col; j++)
        {
            trans_matrix.at(i, j) = m.at(j, i);
        }
    }
    return trans_matrix;
}
