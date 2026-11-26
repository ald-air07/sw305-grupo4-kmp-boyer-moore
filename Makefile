CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude
BUILD    := build

LIB_SRC  := src/naive.cpp src/kmp.cpp src/boyer_moore.cpp
LIB_OBJ  := $(LIB_SRC:src/%.cpp=$(BUILD)/%.o)
BINS     := $(BUILD)/test_strmatch $(BUILD)/bench $(BUILD)/strmatch_cli $(BUILD)/dna_motif

.PHONY: all test bench sanitize plot clean
all: $(BINS)

$(BUILD)/%.o: src/%.cpp include/strmatch/strmatch.hpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD)/test_strmatch: tests/test_strmatch.cpp $(LIB_OBJ)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@
$(BUILD)/bench: bench/bench.cpp $(LIB_OBJ)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@
$(BUILD)/strmatch_cli: apps/strmatch_cli.cpp $(LIB_OBJ)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@
$(BUILD)/dna_motif: apps/dna_motif.cpp $(LIB_OBJ)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

$(BUILD):
	mkdir -p $(BUILD)

test: $(BUILD)/test_strmatch
	./$(BUILD)/test_strmatch

bench: $(BUILD)/bench
	mkdir -p results
	./$(BUILD)/bench --out results/bench.csv

# Compila con AddressSanitizer + UBSan (detecta fugas de memoria y UB).
sanitize:
	$(MAKE) BUILD=build-asan CXXFLAGS="-std=c++17 -O1 -g -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer" build-asan/test_strmatch
	./build-asan/test_strmatch 20000

plot:
	python3 scripts/plot_results.py results/bench.csv results/

clean:
	rm -rf build build-asan
