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

.PHONY: all build run-demo clean

all: build

build: $(TARGETS)

$(BIN):
	@mkdir -p $(BIN) 2>/dev/null || powershell -Command "if(-Not (Test-Path -Path '$(BIN)')) { New-Item -ItemType Directory -Path '$(BIN' ) }"

$(BIN)/%$(EXE_EXT): $(SRCDIR)/%.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

run-demo: build
	python dataset_generator.py
	python run_algorithms.py datasets_demo.txt
	python analyze_results.py

clean:
	-@rm -f $(BIN)/* 2>/dev/null || del /Q "$(BIN)\*" 2>nul || true
