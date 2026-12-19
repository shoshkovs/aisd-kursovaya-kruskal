CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

all: main

main: main.cpp graph.cpp graph.h DynamicArray.h Stack.h Queue.h MergeSort.h DisjointSetUnion.h
	$(CXX) $(CXXFLAGS) -o main main.cpp graph.cpp

test: main
	python3 test.py main.cpp graph.cpp

clean:
	rm -f main main_asan fuzz_report.md

.PHONY: all test clean
