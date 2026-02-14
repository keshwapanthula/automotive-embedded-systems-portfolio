#!/usr/bin/env python3
"""
Code Quality Analyzer for Automotive Embedded Systems
Simulates MISRA-C compliance checking and code metrics
"""

import os
import re
from pathlib import Path

def analyze_code_quality():
    """Perform code quality analysis on the automotive project"""
    
    print("Automotive Code Quality Analysis")
    print("=" * 40)
    print()
    
    # Find all C source files
    src_files = list(Path("src").rglob("*.c"))
    header_files = list(Path("src").rglob("*.h"))
    
    print(f"Analyzing {len(src_files)} C source files...")
    print(f"Analyzing {len(header_files)} header files...")
    print()
    
    # 1. MISRA-C Compliance Checks
    print("1. MISRA-C Compliance Analysis")
    print("-" * 30)
    
    magic_numbers = 0
    null_checks = 0
    documented_functions = 0
    total_lines = 0
    total_functions = 0
    
    for file_path in src_files + header_files:
        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            content = f.read()
            lines = content.split('\n')
            total_lines += len(lines)
            
            # Check for magic numbers (simple heuristic)
            magic_pattern = r'\b\d{2,}\b'
            magic_numbers += len(re.findall(magic_pattern, content))
            
            # Check for NULL pointer handling
            null_checks += content.count('NULL_PTR') + content.count('== NULL')
            
            # Check for documented functions
            documented_functions += content.count('@brief')
            
            # Count functions
            func_pattern = r'^[a-zA-Z_][a-zA-Z0-9_]*\s+[a-zA-Z_][a-zA-Z0-9_]*\s*\('
            total_functions += len(re.findall(func_pattern, content, re.MULTILINE))
    
    print(f"Total lines of code: {total_lines}")
    print(f"Potential magic numbers found: {magic_numbers}")
    print(f"NULL pointer checks: {null_checks}")
    print(f"Documented functions: {documented_functions}")
    print(f"Total functions: {total_functions}")
    print()
    
    # 2. Safety-Critical Analysis
    print("2. Safety-Critical Code Analysis") 
    print("-" * 33)
    
    safety_keywords = 0
    iso_references = 0
    autosar_references = 0
    
    for file_path in src_files + header_files:
        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            content = f.read()
            
            # Safety-related keywords
            safety_keywords += content.count('Safety')
            safety_keywords += content.count('ASIL')
            safety_keywords += content.count('safety')
            
            # ISO 26262 references
            iso_references += content.count('26262')
            iso_references += content.count('ISO')
            
            # AUTOSAR references
            autosar_references += content.count('AUTOSAR')
            autosar_references += content.count('RTE')
            autosar_references += content.count('MCAL')
    
    print(f"Safety-related keywords: {safety_keywords}")
    print(f"ISO standard references: {iso_references}")
    print(f"AUTOSAR references: {autosar_references}")
    print()
    
    # 3. Code Metrics by File
    print("3. Code Metrics by File")
    print("-" * 23)
    
    for file_path in src_files:
        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            content = f.read()
            lines = len(content.split('\n'))
            functions = len(re.findall(r'^\w+\s+\w+\s*\(', content, re.MULTILINE))
            
            print(f"{file_path.name:30s}: {lines:4d} lines, {functions:2d} functions")
    
    print()
    
    # 4. Quality Score Calculation
    print("4. Quality Assessment")
    print("-" * 21)
    
    documentation_score = min(100, (documented_functions / max(1, total_functions)) * 100)
    safety_score = min(100, (safety_keywords / 10) * 100) if safety_keywords > 0 else 0
    
    print(f"Documentation Coverage: {documentation_score:.1f}%")
    print(f"Safety Implementation Score: {safety_score:.1f}%")
    
    if magic_numbers < 50:
        print("✓ Low magic number usage (Good)")
    else:
        print("⚠ High magic number usage (Review needed)")
        
    if null_checks > 20:
        print("✓ Good null pointer handling")
    else:
        print("⚠ Consider more null pointer checks")
    
    print()
    print("Analysis Complete!")
    print("=" * 40)
    
    return {
        'total_lines': total_lines,
        'total_functions': total_functions,
        'documented_functions': documented_functions,
        'safety_score': safety_score,
        'documentation_score': documentation_score
    }

if __name__ == "__main__":
    analyze_code_quality()