# Grammar to CNF Converter - Makefile
# ===================================

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
DEBUG_FLAGS = -g -DDEBUG

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
TARGET_DIR = .

# Target executable
TARGET = Grammar2CNF

# Source files organized by package
MODEL_SOURCES = $(SRC_DIR)/model/Grammar.cpp \
                $(SRC_DIR)/model/Production.cpp \
                $(SRC_DIR)/model/Symbol.cpp

IO_SOURCES = $(SRC_DIR)/io/GraFileHandler.cpp

CONVERTER_SOURCES = $(SRC_DIR)/converter/GrammarTransformer.cpp \
                    $(SRC_DIR)/converter/UnreachableSymbolRemover.cpp \
                    $(SRC_DIR)/converter/EpsilonProductionRemover.cpp \
                    $(SRC_DIR)/converter/UnitProductionRemover.cpp \
                    $(SRC_DIR)/converter/CNFConverter.cpp \
                    $(SRC_DIR)/converter/GrammarCNFPipeline.cpp

# All source files
SOURCES = $(MODEL_SOURCES) $(IO_SOURCES) $(CONVERTER_SOURCES) main.cpp

# Object files
OBJECTS = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

# Include directories
INCLUDES = -I$(INCLUDE_DIR)

# Default target
all: $(TARGET)

# Main target
$(TARGET): $(BUILD_DIR) $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET_DIR)/$(TARGET)
	@echo "Build complete: $(TARGET)"

# Create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)/src/model
	@mkdir -p $(BUILD_DIR)/src/io
	@mkdir -p $(BUILD_DIR)/src/converter

# Generic rule for object files
$(BUILD_DIR)/%.o: %.cpp
	@echo "Compiling $<..."
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(TARGET)

# Test target
test: $(TARGET)
	@echo "Running tests..."
	./$(TARGET) GramaticaTest.txt test_output.gra --verbose

# Clean targets
clean:
	@echo "Cleaning build files..."
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET_DIR)/$(TARGET)
	rm -f test_output.gra

clean-all: clean
	@echo "All clean"

# Documentation with Doxygen
docs:
	@echo "Generating documentation..."
	doxygen Doxyfile
	@echo "Documentation generated in docs/"

# Help target
help:
	@echo "Grammar to CNF Converter - Available targets:"
	@echo ""
	@echo "Building:"
	@echo "  all         - Build the project (default)"
	@echo "  debug       - Build with debug symbols"
	@echo ""
	@echo "Testing:"
	@echo "  test        - Test the program with sample grammar"
	@echo ""
	@echo "Maintenance:"
	@echo "  clean       - Clean build files"
	@echo "  clean-all   - Clean all build files"
	@echo "  docs        - Generate documentation"
	@echo "  format      - Format source code"
	@echo "  help        - Show this help"

# Format target
format:
	@echo "Formatting source code..."
	@if command -v clang-format >/dev/null 2>&1; then \
		find include src -name "*.h" -o -name "*.cpp" | xargs clang-format -i; \
		clang-format -i main.cpp; \
		echo "✓ Code formatted with clang-format"; \
	else \
		./format_code.sh; \
		echo "✓ Code formatted with custom script"; \
	fi

# Install target (optional)
install: $(TARGET)
	@echo "Installing $(TARGET)..."
	cp $(TARGET) /usr/local/bin/
	@echo "Installed to /usr/local/bin/"

# Package info
info:
	@echo "Grammar to CNF Converter"
	@echo "========================"
	@echo "Refactored version with improved architecture:"
	@echo "  - Model package: Grammar, Production, Symbol classes"
	@echo "  - I/O package: File handling with strategy pattern"
	@echo "  - Converter package: Transformation pipeline"
	@echo "  - Improved error handling and logging"
	@echo ""
	@echo "Source files: $(words $(SOURCES)) files"
	@echo "Build directory: $(BUILD_DIR)"
	@echo "Target: $(TARGET)"

# Phony targets
.PHONY: all debug test clean clean-all docs help format install info
