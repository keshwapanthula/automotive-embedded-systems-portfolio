#!/bin/bash
# Build script for E-Powertrain AUTOSAR Interview Demo
# Sandeep Kumar - Senior AUTOSAR Integration Engineer Interview

echo ""
echo "========================================================"
echo "   E-Powertrain AUTOSAR Interview Demo - Build Script"
echo "========================================================"
echo ""

# Check if GCC is available
if ! command -v gcc &> /dev/null; then
    echo "❌ GCC not found!"
    echo ""
    echo "Please install GCC:"
    echo "  • Ubuntu/Debian: sudo apt install build-essential"
    echo "  • CentOS/RHEL: sudo yum groupinstall 'Development Tools'"
    echo "  • macOS: xcode-select --install"
    echo ""
    exit 1
fi

echo "✅ Found GCC compiler"
echo "🔨 Compiling E-Powertrain AUTOSAR demo..."
echo ""

# Compile the demo
gcc -Wall -Wextra -std=c99 -O2 \
    -o interview_demo \
    interview_demo_main.c \
    epowertrain_mcal_pwm.c \
    epowertrain_cdd_battery.c \
    epowertrain_bootloader_uds.c \
    epowertrain_debug_scenario.c \
    -lm

# Check compilation result
if [ $? -ne 0 ]; then
    echo "❌ Compilation failed!"
    exit 1
fi

echo ""
echo "✅ Build successful!"
echo ""
echo "🚀 Ready for interview demonstration!"
echo ""
echo "To run the demo, execute:"
echo "    ./interview_demo"
echo ""
echo "📋 Demo includes:"
echo "   • MCAL PWM Motor Control (SVPWM)"
echo "   • CDD Battery Safety Monitoring"
echo "   • Vector Bootloader with UDS"
echo "   • Systematic Debugging Scenario"
echo "   • Complete AUTOSAR Integration"
echo ""

# Ask if user wants to run the demo now
read -p "Would you like to run the demo now? (Y/N): " answer
if [[ $answer =~ ^[Yy]$ ]]; then
    echo ""
    echo "Starting demo..."
    ./interview_demo
fi

echo ""
echo "🎯 Good luck with your interview tomorrow!"
echo "    You're well prepared with working AUTOSAR demonstrations!"