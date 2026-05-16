
CXX      := g++
CXXFLAGS := -std=c++11 -O2 -Wall
SRC      := src/main.cpp
INCLUDES := -I src
TARGET   := build/algorithm_suite

# Windows detection
ifeq ($(OS), Windows_NT)
    TARGET := build/algorithm_suite.exe
    MKDIR  := mkdir build 2>nul || true
    RM     := del /Q build\* 2>nul || true
else
    MKDIR  := mkdir -p build
    RM     := rm -rf build/
endif

.PHONY: all build run clean

all: build run

build: $(TARGET)

$(TARGET): $(SRC) src/sorting.h src/searching.h src/knapsack.h src/interval_scheduling.h src/test_framework.h
	$(MKDIR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(INCLUDES)
	@echo "Build complete: $(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM)
	@echo "Clean complete."
