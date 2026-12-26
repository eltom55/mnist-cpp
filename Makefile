CXX   = c++
FLAGS = -std=c++20 -O3 -Wall -Wextra -pthread -I.
EXTRA =
SRC   = $(wildcard matrix/*.cpp neural/*.cpp util/*.cpp)
HDR   = $(wildcard matrix/*.hpp neural/*.hpp util/*.hpp)

main: main.cpp $(SRC) $(HDR)
	$(CXX) $(FLAGS) $(EXTRA) main.cpp $(SRC) -o main

# "make test_buffer" builds and runs tests/test_buffer.cpp
test_%: tests/test_%.cpp $(SRC) $(HDR)
	@$(CXX) $(FLAGS) $(EXTRA) -DMNIST_DOUBLE $< $(SRC) -o run_test
	@./run_test

# "make test" runs every test
test:
	@for t in tests/*.cpp; do $(MAKE) -s $$(basename $$t .cpp) || exit 1; done

data:
	mkdir -p data
	for f in train-images-idx3 train-labels-idx1 t10k-images-idx3 t10k-labels-idx1; do \
		curl -f https://ossci-datasets.s3.amazonaws.com/mnist/$$f-ubyte.gz | gunzip > data/$$f-ubyte || exit 1; \
	done

.PHONY: test data
