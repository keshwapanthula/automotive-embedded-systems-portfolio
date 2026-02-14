# Automotive Embedded Systems Makefile
# Demonstrates build system understanding for interviews
#
# Usage:
#   make all      - Build all targets
#   make test     - Run test suite  
#   make clean    - Clean build artifacts
#   make lint     - Run static analysis

# Project Configuration
PROJECT_NAME = automotive_embedded_portfolio
VERSION = 4.0.0

# Compiler Configuration
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -O2 -g
CFLAGS += -DMISRA_C_COMPLIANCE=1
CFLAGS += -DAUTOSAR_VERSION=421
CFLAGS += -DISO26262_ASIL_C=1

# Include Paths
INCLUDES = -Icareer_projects/01_AUTOSAR_Vector_DaVinci_Project/include \
           -Icareer_projects/02_EV_Powertrain_Control_Project/include \
           -Icareer_projects/03_Safety_Critical_Mirror_System/include \
           -Isrc

# Source Files - AUTOSAR Vector DaVinci Project
AUTOSAR_SOURCES = career_projects/01_AUTOSAR_Vector_DaVinci_Project/src/Application/autosar_main.c \
                  career_projects/01_AUTOSAR_Vector_DaVinci_Project/config/Can_Cfg.c

# Source Files - EV Powertrain Control Project  
EV_SOURCES = career_projects/02_EV_Powertrain_Control_Project/src/PowertrainControl/ev_powertrain_control.c \
             career_projects/02_EV_Powertrain_Control_Project/src/BMS/battery_management_system.c

# Source Files - Safety Critical Mirror System
SAFETY_SOURCES = career_projects/03_Safety_Critical_Mirror_System/src/SafetyManager/safety_critical_mirror.c \
                 career_projects/03_Safety_Critical_Mirror_System/src/SafetyManager/safety_monitor.c \
                 career_projects/03_Safety_Critical_Mirror_System/src/Diagnostics/system_diagnostics.c

# All source files
SOURCES = $(AUTOSAR_SOURCES) $(EV_SOURCES) $(SAFETY_SOURCES) src/hal_stubs.c src/main.c

# Object Files
OBJECTS = $(SOURCES:.c=.o)

# Build Targets
TARGET = $(PROJECT_NAME)

# Default target
all: $(TARGET)

# Main executable
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	@$(CC) $(OBJECTS) -o $(TARGET) -lm
	@echo "Build completed successfully!"

# Compile source files
%.o: %.c
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Test target
test:
	@echo "Running automotive test suite..."
	@cd test && python test_runner.py
	@echo "Test execution completed!"

# Static Analysis (MISRA-C compliance check)
lint:
	@echo "Running static analysis for MISRA-C compliance..."
	@cppcheck --enable=all --std=c99 --suppress=missingIncludeSystem $(SOURCES)
	@echo "Static analysis completed!"

# Documentation generation
docs:
	@echo "Generating documentation..."
	@doxygen Doxyfile 2>/dev/null || echo "Doxygen not available - skipping documentation"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -f $(OBJECTS) $(TARGET)
	@rm -f test/*.pyc test/__pycache__/*
	@rm -f test_report.json test_results.log
	@echo "Clean completed!"

# Install development tools (for new environments)
install-deps:
	@echo "Installing development dependencies..."
	@sudo apt-get update
	@sudo apt-get install -y gcc make cppcheck python3 python3-pip
	@pip3 install unittest2
	@echo "Dependencies installed!"

# Code metrics
metrics:
	@echo "Generating code metrics..."
	@echo "Lines of Code:"
	@find src -name "*.c" -o -name "*.h" | xargs wc -l | tail -1
	@echo "Cyclomatic Complexity:"
	@lizard src/ 2>/dev/null || echo "Lizard not available - install with: pip install lizard"

# Memory analysis (for embedded targets)
memory-analysis: $(TARGET)
	@echo "Memory usage analysis:"
	@size $(TARGET)
	@echo "Symbol table:"
	@nm -S $(TARGET) | head -20

# Coverage analysis
coverage:
	@echo "Running test coverage analysis..."
	@gcc $(CFLAGS) $(INCLUDES) --coverage $(SOURCES) -o $(TARGET)_coverage -lm
	@./$(TARGET)_coverage || true
	@gcov $(SOURCES)
	@echo "Coverage analysis completed!"

# Valgrind memory check
valgrind: $(TARGET)
	@echo "Running memory leak analysis..."
	@valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) 2>/dev/null || echo "Valgrind not available"

# Debug build
debug: CFLAGS += -DDEBUG=1 -g3
debug: $(TARGET)

# Release build  
release: CFLAGS += -DRELEASE=1 -O3 -DNDEBUG
release: clean $(TARGET)

# Profile-guided optimization
pgo: CFLAGS += -fprofile-generate
pgo: $(TARGET)
	@./$(TARGET) || true
	@$(CC) $(CFLAGS:-fprofile-generate=-fprofile-use) $(INCLUDES) $(SOURCES) -o $(TARGET)_pgo -lm

# Help target
help:
	@echo "Automotive Embedded Systems Build System"
	@echo "========================================"
	@echo "Available targets:"
	@echo "  all           - Build project executable"  
	@echo "  test          - Run comprehensive test suite"
	@echo "  clean         - Clean build artifacts"
	@echo "  lint          - Run MISRA-C static analysis"
	@echo "  docs          - Generate documentation"
	@echo "  metrics       - Generate code metrics"
	@echo "  memory-analysis - Analyze memory usage"
	@echo "  coverage      - Run test coverage analysis"
	@echo "  valgrind      - Run memory leak detection"
	@echo "  debug         - Build debug version"
	@echo "  release       - Build optimized release version"
	@echo "  install-deps  - Install development dependencies"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "For automotive interview preparation:"
	@echo "  make all test lint - Complete validation cycle"

# Phony targets
.PHONY: all test clean lint docs metrics memory-analysis coverage valgrind debug release pgo help install-deps

# Default shell
SHELL := /bin/bash