#!/bin/bash
# lint.bat - Simple code quality check for Windows
# Automotive embedded code quality analysis

echo "Automotive Code Quality Analysis"
echo "================================"
echo ""

echo "1. Checking for MISRA-C compliance patterns..."
echo ""

# Check for basic MISRA-C violations
echo "Checking for magic numbers..."
grep -n "[^a-zA-Z_][0-9][0-9][0-9]" src/**/*.c | head -5

echo ""
echo "Checking for potential null pointer issues..."  
grep -n "NULL" src/**/*.c | head -5

echo ""
echo "Checking for proper function documentation..."
grep -c "@brief" src/**/*.c

echo ""
echo "2. Code Complexity Analysis"
echo "=========================="
echo ""

echo "Lines of code per file:"
for file in src/**/*.c; do
    if [ -f "$file" ]; then
        lines=$(wc -l < "$file")
        echo "$file: $lines lines"
    fi
done

echo ""
echo "3. Function Analysis"
echo "==================="
echo ""

echo "Function count per file:"
for file in src/**/*.c; do
    if [ -f "$file" ]; then
        funcs=$(grep -c "^[a-zA-Z].*(" "$file")
        echo "$file: $funcs functions"
    fi
done

echo ""
echo "4. Safety-Critical Analysis"
echo "============================"
echo ""

echo "ASIL-C related code:"
grep -r "ASIL" src/ | wc -l

echo "Safety monitor functions:"
grep -r "Safety" src/ | wc -l

echo "ISO 26262 references:"
grep -r "26262" src/ | wc -l

echo ""
echo "Code Quality Check Complete!"
echo "================================"