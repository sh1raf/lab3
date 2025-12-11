#!/bin/bash
# diagnostic.sh

echo "=== Diagnostic Script ==="

# Очистка
echo "1. Cleaning..."
find . -name "*.gcda" -delete
find . -name "*.gcno" -delete
find . -name "*.gcov" -delete
rm -f test_program
rm -rf obj coverage

# Компиляция
echo "2. Compiling..."
make coverage-simple

# Проверка компиляции
if [ ! -f test_program ]; then
    echo "ERROR: Compilation failed!"
    exit 1
fi

echo "3. Checking coverage files..."
echo "GCDA files:"
find . -name "*.gcda" -type f | head -10

echo "=== Diagnostic Complete ==="