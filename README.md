# mnist.cpp

A handwritten digit recogniser in C++20, written from scratch to learn the language and the maths.
Inspired by [mnist-from-scratch](https://github.com/markkraay/mnist-from-scratch).

## Build

Needs CMake 3.21+ and a C++20 compiler. On a Mac: `xcode-select --install` and `brew install cmake`.

```bash
./scripts/get_data.sh                                    # MNIST into data/, about 55 MB
cmake --preset debug && cmake --build --preset debug
./build/debug/hello
./build/debug/unit_tests                                 # run from the repo root
```

| Preset | Use it for |
|---|---|
| `debug` | Everyday work, with address and undefined-behaviour sanitizers |
| `release` | Training and timing |
| `double` | Gradient checks |
| `tsan` | Finding data races |

New `.cpp` files in `src/`, `apps/` and `tests/` are picked up automatically. Each file in `apps/` becomes its own program.
