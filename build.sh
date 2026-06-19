#!/bin/bash
set -e

echo "Building Aicut..."

# Create build directory
mkdir -p build

# Configure CMake
cmake -S . -B build

# Build the project
cmake --build build -j$(nproc)

echo "Build successful! Run with: ./build/aicut"
