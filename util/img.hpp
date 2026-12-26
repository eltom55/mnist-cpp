#pragma once
#include <string>
#include "../matrix/matrix.hpp"

struct Img {
    Matrix* pixels;
    int label;
};

Img* loadImages(std::string imageFile, std::string labelFile, int count);
void printImage(const Img& img);
void freeImages(Img* images, int count);
