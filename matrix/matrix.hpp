#pragma once

class Matrix {
public:
    Matrix(int rows, int cols);
    ~Matrix();

    void print();

private:
    int rows;
    int cols;
    double* data;
};
