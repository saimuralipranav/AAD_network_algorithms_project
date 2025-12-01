OS := $(shell uname -s 2>/dev/null || echo Unknown)
ifeq ($(OS),Unknown)
  ifneq (,$(findstring Windows_NT,$(OS)))
    OS := Windows_NT
  endif
endif

ifeq ($(OS),Windows_NT)
  EXE_EXT := .exe
else
  EXE_EXT :=
endif

BIN := bin
CXX := g++
CXXFLAGS := -O2 -std=c++17
SRCDIR := src

SRCS := $(SRCDIR)/dinic.cpp $(SRCDIR)/edmonds_karp.cpp $(SRCDIR)/ford_fulkerson.cpp $(SRCDIR)/push_relabel.cpp $(SRCDIR)/mincut_extractor.cpp
TARGETS := $(patsubst $(SRCDIR)/%.cpp,$(BIN)/%$(EXE_EXT),$(SRCS))

.PHONY: all build clean clean-data clean-results clean-all

all: build

build: $(TARGETS)

$(BIN):
	@mkdir -p $(BIN)

$(BIN)/%$(EXE_EXT): $(SRCDIR)/%.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(BIN)/*

clean-data:
	rm -rf datasets/graphs/*/*.in datasets/graphs/manifest.json

clean-results:
	rm -f results.csv avg_runtimes.csv best_algorithms_per_type.csv best_algorithms_per_capacity.csv correctness_summary.csv
	rm -rf scalability_plots/*

clean-all: clean clean-data clean-results
