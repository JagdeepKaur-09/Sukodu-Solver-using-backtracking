# Makefile for Sudoku Solver
# Supports Linux, macOS, and Windows (MinGW)

CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET   = sudoku_solver
SRCS     = main.cpp sudoku.cpp
OBJS     = $(SRCS:.cpp=.o)

# Detect OS for platform-specific settings
ifeq ($(OS), Windows_NT)
    TARGET  := $(TARGET).exe
    RM      = del /Q
else
    RM      = rm -f
endif

# Default target
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful: $(TARGET)"

%.o: %.cpp sudoku.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(TARGET)

.PHONY: all clean
