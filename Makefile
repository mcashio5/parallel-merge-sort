CXX := g++
CXXFLAGS := -O3 -std=c++17 -Wall -Wextra -fopenmp -Iinclude
LDFLAGS := -fopenmp

SRC_DIR := src
BIN_DIR := bin

TARGETS := $(BIN_DIR)/mergesort_seq $(BIN_DIR)/mergesort_par

all: $(TARGETS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/mergesort_seq: $(SRC_DIR)/mergesort_seq.cpp include/mergesort_common.hpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN_DIR)/mergesort_par: $(SRC_DIR)/mergesort_par.cpp include/mergesort_common.hpp include/omp_tasking.hpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -rf $(BIN_DIR)
	rm -f results/*.csv slurm/*.out slurm/*.err

.PHONY: all clean
