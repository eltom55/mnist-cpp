#pragma once

class Matrix {
public:
    Matrix(int rows, int cols);
    ~Matrix();
    Matrix(const Matrix& rhs);
    Matrix& operator=(const Matrix& rhs);
    
    double at(int r, int c) const;
    double& at(int r, int c);
    void fill(double value);
    void print();
    int getRows() const;
    int getCols() const;

private:
    int rows;
    int cols;
    double* data;
};
