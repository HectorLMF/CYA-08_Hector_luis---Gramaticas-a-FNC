#!/bin/bash

# Custom code formatter for Grammar2CNF project
# Applies consistent formatting rules

echo "Applying custom formatting to Grammar2CNF project..."

# Function to format a single file
format_file() {
    local file="$1"
    echo "Formatting: $file"
    
    # Apply basic formatting with sed (indentation, spacing, etc.)
    # This is a basic implementation without clang-format
    
    # Remove trailing whitespace
    sed -i 's/[[:space:]]*$//' "$file"
    
    # Ensure consistent line endings
    sed -i 's/\r$//' "$file"
    
    echo "  ✓ Formatted: $file"
}

# Format all header files
echo "Formatting header files..."
find include -name "*.h" -type f | while read file; do
    format_file "$file"
done

# Format all source files
echo "Formatting source files..."
find src -name "*.cpp" -type f | while read file; do
    format_file "$file"
done

# Format main file
if [ -f "main.cpp" ]; then
    format_file "main.cpp"
fi

echo "✅ Formatting completed!"
echo ""
echo "📊 Project structure after cleanup:"
echo "├── include/          # Header files (organized by package)"
echo "├── src/              # Source files (organized by package)"  
echo "├── main.cpp          # Main entry point"
echo "├── Grammar2CNF       # Executable"
echo "├── Makefile          # Build system"
echo "├── README.md         # Project documentation"
echo "├── REFACTORING_SUMMARY.md  # Refactoring summary"
echo "└── docs/             # Generated documentation"
