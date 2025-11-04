#!/bin/bash

# Grammar2CNF Project Setup Script
# =================================

echo "🚀 Setting up Grammar2CNF project..."
echo ""

# Project information
PROJECT_NAME="Grammar2CNF"
VERSION="2.0.0"
AUTHOR="CyA 2025-2026 - Práctica 8"

echo "📋 Project: $PROJECT_NAME v$VERSION"
echo "👤 Author: $AUTHOR"
echo ""

# Check dependencies
echo "🔍 Checking dependencies..."

# Check g++
if command -v g++ >/dev/null 2>&1; then
    echo "✅ g++ found: $(g++ --version | head -n1)"
else
    echo "❌ g++ not found. Please install g++."
    exit 1
fi

# Check make
if command -v make >/dev/null 2>&1; then
    echo "✅ make found: $(make --version | head -n1)"
else
    echo "❌ make not found. Please install make."
    exit 1
fi

# Check optional tools
if command -v clang-format >/dev/null 2>&1; then
    echo "✅ clang-format found: $(clang-format --version | head -n1)"
    HAS_CLANG_FORMAT=true
else
    echo "⚠️  clang-format not found. Custom formatter will be used."
    HAS_CLANG_FORMAT=false
fi

if command -v doxygen >/dev/null 2>&1; then
    echo "✅ doxygen found: $(doxygen --version)"
    HAS_DOXYGEN=true
else
    echo "⚠️  doxygen not found. Documentation generation will be limited."
    HAS_DOXYGEN=false
fi

echo ""

# Build project
echo "🔨 Building project..."
if make clean-all >/dev/null 2>&1 && make all; then
    echo "✅ Project built successfully!"
else
    echo "❌ Build failed!"
    exit 1
fi

echo ""

# Test project
echo "🧪 Testing project..."
if make test >/dev/null 2>&1; then
    echo "✅ Tests passed!"
else
    echo "❌ Tests failed!"
    exit 1
fi

echo ""

# Project statistics
echo "📊 Project Statistics:"
echo "├── Header files: $(find include -name "*.h" | wc -l)"
echo "├── Source files: $(find src -name "*.cpp" | wc -l)"
echo "├── Total lines of code: $(find include src main.cpp -name "*.h" -o -name "*.cpp" | xargs wc -l | tail -n1 | awk '{print $1}')"
echo "├── Packages: $(find include -mindepth 1 -maxdepth 1 -type d | wc -l)"
echo "└── Test files: $(find . -name "*.txt" | wc -l)"

echo ""

# Usage information
echo "🎯 Quick Start:"
echo "  Build:     make all"
echo "  Test:      make test"
echo "  Help:      make help"
echo "  Usage:     ./Grammar2CNF input.gra output.gra [--verbose]"

echo ""

# Final status
echo "🎉 Setup completed successfully!"
echo ""
echo "📖 Next steps:"
echo "  1. Read README.md for detailed information"
echo "  2. Run './Grammar2CNF --help' for usage"
echo "  3. Try: ./Grammar2CNF GramaticaTest.txt output.gra --verbose"

if [ "$HAS_DOXYGEN" = true ]; then
    echo "  5. Generate docs: make docs"
fi

if [ "$HAS_CLANG_FORMAT" = true ]; then
    echo "  6. Format code: make format"
fi

echo ""
echo "✨ Happy coding!"
