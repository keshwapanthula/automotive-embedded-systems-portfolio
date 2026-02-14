#!/usr/bin/env python3
"""
MATLAB Demo Launcher
Checks for MATLAB installation and runs the demo
"""

import subprocess
import sys
import os
import platform

def find_matlab():
    """Try to find MATLAB installation"""
    print("Searching for MATLAB installation...")
    
    # Try running matlab command
    try:
        result = subprocess.run(['matlab', '-batch', 'disp("MATLAB found")'], 
                              capture_output=True, text=True, timeout=10)
        if result.returncode == 0:
            print("✓ MATLAB found in PATH")
            return True
    except (FileNotFoundError, subprocess.TimeoutExpired):
        pass
    
    # Check common installation paths
    common_paths = []
    if platform.system() == 'Windows':
        common_paths = [
            r'C:\Program Files\MATLAB\R2024a\bin\matlab.exe',
            r'C:\Program Files\MATLAB\R2023b\bin\matlab.exe',
            r'C:\Program Files\MATLAB\R2023a\bin\matlab.exe',
            r'C:\Program Files\MATLAB\R2022b\bin\matlab.exe',
        ]
    elif platform.system() == 'Linux':
        common_paths = [
            '/usr/local/MATLAB/R2024a/bin/matlab',
            '/usr/local/MATLAB/R2023b/bin/matlab',
            '/opt/MATLAB/R2024a/bin/matlab',
        ]
    elif platform.system() == 'Darwin':  # macOS
        common_paths = [
            '/Applications/MATLAB_R2024a.app/bin/matlab',
            '/Applications/MATLAB_R2023b.app/bin/matlab',
        ]
    
    for path in common_paths:
        if os.path.exists(path):
            print(f"✓ MATLAB found at: {path}")
            return path
    
    return None

def main():
    print("╔════════════════════════════════════════════════╗")
    print("║   MATLAB/Simulink Demo Launcher                ║")
    print("╚════════════════════════════════════════════════╝\n")
    
    # Find MATLAB
    matlab_path = find_matlab()
    
    if not matlab_path:
        print("❌ MATLAB not found!\n")
        print("MATLAB is required to run these model-based design scripts.\n")
        print("Options:")
        print("1. Install MATLAB from: https://www.mathworks.com/products/matlab.html")
        print("2. Add MATLAB to your system PATH")
        print("3. Run the C implementation instead (no MATLAB required):")
        print("   cd ../")
        print("   python examples/run_ecu_example.py\n")
        return 1
    
    # Change to scripts directory
    script_dir = os.path.join(os.path.dirname(__file__), 'scripts')
    os.chdir(script_dir)
    
    print(f"\nWorking directory: {os.getcwd()}")
    print("\nLaunching MATLAB demo...")
    print("This will:")
    print("  1. Initialize BMS and Safety parameters")
    print("  2. Run BMS simulation (may take 1-2 minutes)")
    print("  3. Generate plots and analysis")
    print("  4. Display results\n")
    
    # Run MATLAB
    if isinstance(matlab_path, bool):  # Found in PATH
        cmd = ['matlab', '-batch', 'Master_Demo']
    else:  # Explicit path
        cmd = [matlab_path, '-batch', 'Master_Demo']
    
    try:
        result = subprocess.run(cmd, timeout=300)  # 5 minute timeout
        
        if result.returncode == 0:
            print("\n" + "="*60)
            print("✓ Demo completed successfully!")
            print("="*60)
            print("\nResults saved to: BMS_SimulationResults.mat")
            print("\nTo view results:")
            print("1. Open MATLAB")
            print("2. load('BMS_SimulationResults.mat')")
            print("3. plot(BMS_Results.Time, BMS_Results.SOC)")
            return 0
        else:
            print(f"\n❌ MATLAB demo failed with code {result.returncode}")
            return result.returncode
            
    except subprocess.TimeoutExpired:
        print("\n⚠ Demo timed out (>5 minutes)")
        print("This may indicate MATLAB is waiting for user input")
        return 1
    except KeyboardInterrupt:
        print("\n\n⚠ Demo interrupted by user")
        return 130

if __name__ == '__main__':
    sys.exit(main())
