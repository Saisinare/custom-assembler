#!/bin/bash
# Build script for Helios project

set -e

echo "Building Helios..."
mkdir -p build
cd build
cmake ..
cmake --build . --parallel
cd ..

echo "Build complete!"
echo ""
echo "To test the lexer:"
echo "  ./build/test_lexer tests/hello.asm"
echo ""
echo "To assemble:"
echo "  ./build/helios-as tests/hello.asm -o hello.o"
echo ""
echo "To link:"
echo "  ./build/helios-ld hello.o -o hello"
