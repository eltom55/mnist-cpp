#include "matrix.hpp"
#include <iostream>
#include <string>

using namespace std;

Matrix::Matrix(int rows, int cols)
    : rows(rows), cols(cols), data(new double[rows * cols]) {}

Matrix::~Matrix()
{
    delete[] data;
}

Matrix::Matrix(const Matrix& rhs)
    : rows(rhs.rows), cols(rhs.cols), data(new double[rhs.rows * rhs.cols])
{
    int size = rows * cols;
    for(int i = 0; i < size; i++)
    {
        data[i] = rhs.data[i];
    }
}

Matrix& Matrix::operator=(const Matrix& rhs)
{
    if(this != &rhs)
    {
        delete [] data;
        rows = rhs.rows;
        cols = rhs.cols;
        data = new double[rhs.rows * rhs.cols];
        int size = rows * cols;
        for(int i = 0; i < size; i++)
        {
            data[i] = rhs.data[i]; 
        }
    }
    return *this;
}

void Matrix::print()
{
    //int size = rows * cols;
    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            cout << data[(i * cols) + j] << " " ;
        }
        cout << endl;
    }
    

}

double& Matrix::at(int r, int c)
{
    return data[(r * cols) + c];
}

double Matrix::at(int r, int c) const
{
    return data[(r * cols) + c];
}

int Matrix::getRows() const
{
    return rows;
}

int Matrix::getCols() const
{
    return cols;
}

void Matrix::fill(double value)
{
    int size = rows * cols;
    for(int i = 0; i < size; i++)
    {
        data[i] = value;
    }
}
