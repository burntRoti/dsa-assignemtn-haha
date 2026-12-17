CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
HEADERS  = $(wildcard include/*.hpp)

all: graph_engine unit_tests

graph_engine: src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) src/main.cpp -o graph_engine

unit_tests: src/unit_tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) src/unit_tests.cpp -o unit_tests

test: unit_tests
	./unit_tests

bench: graph_engine
	./graph_engine --bench

clean:
	rm -f graph_engine unit_tests *.exe

.PHONY: all test bench clean
