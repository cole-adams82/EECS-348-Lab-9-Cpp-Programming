# EECS 348 – Software Engineering I
# Lab 9: C++ Programming
# File: Makefile
# Author: Cole Adams
#
# Description:
# 	Makefile to compile matrixoperations.cpp
#
# Usage:
# 	make		– build matrixoperations
#	make run	– build and run the program
#	make clean	– remove executables

# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Targets
TARGET = matrixoperations
SRC = matrixoperations.cpp

# Default target (builds program)
all: $(TARGET)

# Build rule
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Run rule
run: $(TARGET)
	./$(TARGET)

# Clean rule
clean:
	rm -f $(TARGET)