# Ndërtim i shpejtë me g++ pa CMake:  make  |  make test  |  make clean
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
LIB_SRC  := src/Task.cpp src/TaskManager.cpp src/Storage.cpp src/Filters.cpp src/Statistics.cpp src/Menu.cpp

all: build/studyflow

build/studyflow: $(LIB_SRC) src/main.cpp $(wildcard include/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(LIB_SRC) src/main.cpp -o $@

build/studyflow_tests: $(LIB_SRC) tests/test_main.cpp $(wildcard include/*.h)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(LIB_SRC) tests/test_main.cpp -o $@

test: build/studyflow_tests
	./build/studyflow_tests

clean:
	rm -rf build

.PHONY: all test clean
