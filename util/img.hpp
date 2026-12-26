#pragma once
#include <string>
#include <vector>
#include "../matrix/matrix.hpp"

struct Img {
    Matrix pixels;
    int label;
};

std::vector<Img> loadImages(std::string imageFile, std::string labelFile);
