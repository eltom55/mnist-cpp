#pragma once
#include "matrix/matrix.hpp"
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

// The C++ version of util/img.h.
struct Img {
    Matrix pixels;     // 28 x 28, values from 0 to 1
    int label = 0;     // 0 to 9
};

std::uint32_t read_be_u32(std::istream& in);

// csv_to_imgs, but for the original MNIST files. Throws std::runtime_error on a bad file.
std::vector<Img> load_mnist(const std::string& images, const std::string& labels,
                            std::size_t limit = SIZE_MAX);
