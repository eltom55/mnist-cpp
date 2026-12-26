#pragma once
#include "matrix/matrix.hpp"
#include "util/img.hpp"
#include <cstddef>
#include <iosfwd>
#include <random>
#include <span>

// The C++ version of neural/nn.h.
class NeuralNetwork {
public:
    // network_create, with random starting weights
    NeuralNetwork(std::size_t input, std::size_t hidden, std::size_t output,
                  double learning_rate, std::mt19937& rng);
    // From given weights: hidden is (hidden x input), output is (output x hidden).
    NeuralNetwork(Matrix hidden, Matrix output, double learning_rate);

    Matrix predict(const Matrix& input) const;                // network_predict
    void train(const Matrix& input, const Matrix& target);    // network_train

    void save(std::ostream& out) const;                       // network_save
    static NeuralNetwork load(std::istream& in);              // network_load

    const Matrix& hidden_weights() const;
    const Matrix& output_weights() const;

private:
    Matrix hidden_weights_;
    Matrix output_weights_;
    double learning_rate_;
};

void train_images(NeuralNetwork& net, std::span<const Img> images);        // network_train_batch_imgs
double accuracy(const NeuralNetwork& net, std::span<const Img> images);    // network_predict_imgs
