CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wconversion -g -Isrc -Itests $(EXTRA)
LIB = build/Graph.o build/Algorithms.o

all: build/demo
	./build/demo

build/demo: demo.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/tests: tests/test_graph.cpp tests/test_algorithms.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp $(wildcard src/*.hpp)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: build/tests
	./build/tests

clean:
	rm -rf build

.PHONY: all test clean
