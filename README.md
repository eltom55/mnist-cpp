# mnist.cpp

A handwritten digit recogniser in C++, written from scratch to learn the language and the maths.
Inspired by [mnist-from-scratch](https://github.com/markkraay/mnist-from-scratch).

```
main.cpp              commands: train, predict, show
matrix/matrix         the matrix and its memory
matrix/ops            add, subtract, dot, transpose
util/img              loads the images
neural/activations    sigmoid, softmax
neural/nn             the network: predict, train, save, load
```

```bash
make data           # download MNIST into data/ (once)
make && ./main      # build and run
make test_buffer    # build and run tests/test_buffer.cpp
make test           # run every test
```
