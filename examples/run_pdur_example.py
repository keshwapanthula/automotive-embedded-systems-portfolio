#!/usr/bin/env python3
"""
PDU Router Example Runner
Compiles and executes the AUTOSAR PDU Router demonstration
"""

import subprocess
import sys
import os

def run_command(cmd, description):
    """Execute a command and print output"""
    print(f"\n{'='*60}")
    print(f"{description}")
    print(f"{'='*60}")
    
    result = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    
    if result.stdout:
        print(result.stdout)
    if result.stderr:
        print(result.stderr, file=sys.stderr)
    
    return result.returncode == 0

def main():
    """Main execution function"""
    
    print("╔════════════════════════════════════════════════════╗")
    print("║   AUTOSAR PDU Router Example Runner               ║")
    print("║   Compiling and Running PDU Routing Demo          ║")
    print("╚════════════════════════════════════════════════════╝")
    
    # Change to project root directory
    os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    
    # Compilation command
    compile_cmd = (
        "gcc -std=c99 -Wall -Wextra -O2 "
        "-I. -Isrc -Isrc/autosar -Isrc/autosar/bsw "
        "examples/pdur_example.c "
        "src/autosar/bsw/PduR.c "
        "src/autosar/Det.c "
        "-o pdur_example.exe"
    )
    
    # Compile the PDU Router example
    if not run_command(compile_cmd, "🔨 COMPILING PDU ROUTER EXAMPLE"):
        print("\n❌ Compilation FAILED!")
        return 1
    
    print("\n✅ Compilation successful!")
    
    # Run the PDU Router example
    if not run_command("./pdur_example.exe", "▶️  RUNNING PDU ROUTER DEMONSTRATION"):
        print("\n❌ Execution FAILED!")
        return 1
    
    print("\n" + "="*60)
    print("✅ PDU Router demonstration completed successfully!")
    print("="*60)
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
