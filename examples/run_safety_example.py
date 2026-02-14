#!/usr/bin/env python3
"""
Safety Live Example Runner
Compiles and executes the Active-Passive Safety System demonstration
"""

import os
import sys
import subprocess
import platform
from pathlib import Path

def print_header(text):
    """Print formatted header"""
    print("\n" + "="*70)
    print(f"  {text}")
    print("="*70)

def compile_safety_example():
    """Compile the safety live example"""
    print_header("COMPILING SAFETY SYSTEM EXAMPLE")
    
    # Get workspace root
    script_dir = Path(__file__).parent
    workspace_root = script_dir.parent
    
    # Source files
    sources = [
        "examples/safety_live_example.c",
        "src/application/safety/ActivePassiveSafety.c",
        "src/stubs.c"
    ]
    
    # Include directories
    includes = [
        "src",
        "src/application/safety",
        "src/autosar",
        "src/autosar/bsw"
    ]
    
    # Output executable
    output = "safety_example.exe" if platform.system() == "Windows" else "safety_example"
    
    # Build GCC command
    gcc_cmd = ["gcc"]
    
    # Add optimization and warning flags
    gcc_cmd.extend([
        "-O2",
        "-Wall",
        "-Wextra",
        "-std=c99"
    ])
    
    # Add include directories
    for inc in includes:
        gcc_cmd.append(f"-I{inc}")
    
    # Add source files
    for src in sources:
        src_path = workspace_root / src
        if not src_path.exists():
            print(f"❌ ERROR: Source file not found: {src}")
            return False
        gcc_cmd.append(str(src_path))
    
    # Add math library
    gcc_cmd.extend(["-lm", "-o", output])
    
    print(f"\n[COMPILE] Building safety example...")
    print(f"[COMMAND] {' '.join(gcc_cmd)}\n")
    
    try:
        result = subprocess.run(
            gcc_cmd,
            cwd=workspace_root,
            capture_output=True,
            text=True,
            timeout=30
        )
        
        if result.returncode == 0:
            print("✓ Compilation successful!")
            print(f"✓ Executable created: {output}")
            return True
        else:
            print("❌ Compilation failed!")
            print("\nCompiler Output:")
            print(result.stdout)
            print(result.stderr)
            return False
            
    except subprocess.TimeoutExpired:
        print("❌ Compilation timeout!")
        return False
    except FileNotFoundError:
        print("❌ GCC compiler not found!")
        print("   Please install GCC (MinGW on Windows, gcc on Linux)")
        return False
    except Exception as e:
        print(f"❌ Compilation error: {e}")
        return False

def run_safety_example():
    """Run the compiled safety example"""
    print_header("RUNNING SAFETY SYSTEM DEMONSTRATION")
    
    workspace_root = Path(__file__).parent.parent
    output = "safety_example.exe" if platform.system() == "Windows" else "./safety_example"
    
    executable = workspace_root / output.replace("./", "")
    
    if not executable.exists():
        print(f"❌ Executable not found: {executable}")
        return False
    
    print(f"\n[EXECUTE] Running: {output}\n")
    
    try:
        result = subprocess.run(
            [str(executable)],
            cwd=workspace_root,
            timeout=60
        )
        
        if result.returncode == 0:
            print_header("EXECUTION COMPLETED SUCCESSFULLY")
            return True
        else:
            print(f"\n❌ Execution failed with return code: {result.returncode}")
            return False
            
    except subprocess.TimeoutExpired:
        print("\n❌ Execution timeout!")
        return False
    except Exception as e:
        print(f"\n❌ Execution error: {e}")
        return False

def main():
    """Main execution flow"""
    print("\n╔═══════════════════════════════════════════════════════════╗")
    print("║   ACTIVE-PASSIVE SAFETY SYSTEM                            ║")
    print("║   Live Example Runner                                     ║")
    print("║   ASIL-D Safety-Critical System Demonstration             ║")
    print("╚═══════════════════════════════════════════════════════════╝")
    
    # Check platform
    print(f"\n[INFO] Platform: {platform.system()} {platform.machine()}")
    print(f"[INFO] Python: {sys.version.split()[0]}")
    
    # Step 1: Compile
    if not compile_safety_example():
        print("\n❌ Failed to compile safety example!")
        print("   Please check compiler installation and source files.")
        return 1
    
    # Step 2: Run
    if not run_safety_example():
        print("\n❌ Failed to run safety example!")
        return 1
    
    # Success
    print("\n✓ Safety system demonstration completed successfully!")
    print("\n[NEXT STEPS]")
    print("  1. Review the test results")
    print("  2. Run unit tests: python test_safety.py")
    print("  3. Check documentation: docs/SAFETY_MODULE_DOCUMENTATION.md")
    print("  4. Integrate with your ECU Manager\n")
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
