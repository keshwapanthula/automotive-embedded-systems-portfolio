#!/usr/bin/env python3
"""
Run BCM Live Example
Demonstrates Body Control Module functionality with practical scenarios
"""

import os
import sys
import subprocess

def main():
    print("="*60)
    print("BODY CONTROL MODULE - LIVE EXAMPLE RUNNER")
    print("="*60)
    print()
    
    # Get workspace root
    workspace_root = os.path.dirname(os.path.abspath(__file__))
    workspace_root = os.path.dirname(workspace_root)  # Go up one level from examples
    
    example_src = os.path.join(workspace_root, "examples", "bcm_live_example.c")
    bcm_src = os.path.join(workspace_root, "src", "application", "body_control", "BodyControlModule.c")
    bcm_header = os.path.join(workspace_root, "src", "application", "body_control")
    autosar_header = os.path.join(workspace_root, "src", "autosar")
    
    # Check if source files exist
    if not os.path.exists(example_src):
        print(f"ERROR: Example source not found: {example_src}")
        return 1
    
    if not os.path.exists(bcm_src):
        print(f"ERROR: BCM source not found: {bcm_src}")
        return 1
    
    print("[1/3] Compiling Body Control Module...")
    print(f"  Source: {os.path.basename(example_src)}")
    print(f"  BCM Module: {os.path.basename(bcm_src)}")
    
    # Compile command
    output_exe = os.path.join(workspace_root, "bcm_example.exe")
    
    compile_cmd = [
        "gcc",
        "-o", output_exe,
        example_src,
        bcm_src,
        f"-I{bcm_header}",
        f"-I{autosar_header}",
        "-DUNUSED(x)=(void)(x)",
        "-std=c99",
        "-Wall"
    ]
    
    try:
        result = subprocess.run(compile_cmd, capture_output=True, text=True)
        if result.returncode != 0:
            print(f"\n✗ Compilation failed!")
            print(result.stderr)
            return 1
        print("  ✓ Compilation successful\n")
    except FileNotFoundError:
        print("\n✗ GCC compiler not found!")
        print("  Please install MinGW or GCC for Windows")
        return 1
    
    print("[2/3] Running BCM Live Example...")
    print("-" * 60)
    
    try:
        result = subprocess.run([output_exe], capture_output=False, text=True)
        print("-" * 60)
        print("  ✓ Example execution complete\n")
    except Exception as e:
        print(f"\n✗ Execution failed: {e}")
        return 1
    
    print("[3/3] Cleaning up...")
    try:
        if os.path.exists(output_exe):
            os.remove(output_exe)
        print("  ✓ Temporary files removed\n")
    except:
        pass
    
    print("="*60)
    print("BCM LIVE EXAMPLE COMPLETE")
    print("="*60)
    print("\nDemonstrated Features:")
    print("  • Automatic headlight control")
    print("  • Rain-sensing wipers")
    print("  • Auto-lock at speed")
    print("  • Courtesy lighting")
    print("  • Coming home lighting")
    print("  • Emergency mode")
    print("  • Turn signals & hazards")
    print("  • Climate control integration")
    print("\n" + "="*60 + "\n")
    
    return 0

if __name__ == '__main__':
    sys.exit(main())
