# Makefile for Memory Management Matrix Benchmark

CXX = g++
CXXFLAGS = -g -Wall -O0 -std=c++11

all: matrix

matrix: matrix.cpp
	$(CXX) $(CXXFLAGS) matrix.cpp -o matrix

clean:
	rm -f matrix