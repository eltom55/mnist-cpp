#pragma once
#include <cstddef>
#include <iosfwd>
#include <random>
#include <span>

// The C++ version of matrix/matrix.h.
// Row by row in one block of memory: element (r, c) is at r * cols + c.
class Matrix {
public:
    Matrix() = default;
    Matrix(std::size_t rows, std::size_t cols, double fill = 0);  // matrix_create, matrix_fill
    ~Matrix();                                                    // matrix_free

    Matrix(const Matrix& other);                                  // matrix_copy
    Matrix& operator=(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    Matrix& operator=(Matrix&& other) noexcept;

    std::size_t rows() const;
    std::size_t cols() const;
    std::size_t size() const;                                     // rows * cols

    double& operator()(std::size_t r, std::size_t c);             // m->entries[r][c]
    const double& operator()(std::size_t r, std::size_t c) const;
    double& at(std::size_t r, std::size_t c);                     // checked, throws std::out_of_range
    const double& at(std::size_t r, std::size_t c) const;

    std::span<double> flat();                                     // all elements in order
    std::span<const double> flat() const;

private:
    std::size_t rows_ = 0;
    std::size_t cols_ = 0;
    double* data_ = nullptr;
};

std::ostream& operator<<(std::ostream& out, const Matrix& m);        // matrix_print
void randomize(Matrix& m, double limit, std::mt19937& rng);          // matrix_randomize
std::size_t argmax(std::span<const double> values);                  // matrix_argmax
Matrix flatten(const Matrix& m);                                     // matrix_flatten, to a column
void save_matrix(std::ostream& out, const Matrix& m);                // matrix_save
Matrix load_matrix(std::istream& in);                                // matrix_load
