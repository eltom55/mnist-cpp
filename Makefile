main: main.cpp */*.cpp */*.hpp
	c++ -std=c++20 -O3 -Wall main.cpp */*.cpp -o main

run: main
	./main

clean:
	rm -f main

.PHONY: run clean
