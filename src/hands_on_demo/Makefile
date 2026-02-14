# Makefile for E-Powertrain AUTOSAR Interview Demo
# Sandeep Kumar - Senior AUTOSAR Integration Engineer Interview

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm
TARGET = interview_demo

# Source files
SRCS = interview_demo_main.c \
       epowertrain_mcal_pwm.c \
       epowertrain_cdd_battery.c \
       epowertrain_bootloader_uds.c \
       epowertrain_debug_scenario.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Build the demo executable
$(TARGET): $(OBJS)
	@echo "Building E-Powertrain AUTOSAR Interview Demo..."
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "✅ Build successful! Run with: ./$(TARGET)"

# Compile source files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
	@echo "✅ Clean complete"

# Quick build and run for demo
demo: all
	@echo "\n🚀 Starting E-Powertrain AUTOSAR Interview Demo..."
	./$(TARGET)

# Print build information
info:
	@echo "E-Powertrain AUTOSAR Interview Demo Build Info"
	@echo "============================================="
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Libraries: $(LDFLAGS)"
	@echo "Sources: $(SRCS)"
	@echo "Target: $(TARGET)"

# Help target
help:
	@echo "Available targets:"
	@echo "  all    - Build the interview demo"
	@echo "  demo   - Build and run the demo"
	@echo "  clean  - Remove build artifacts"
	@echo "  info   - Show build information"
	@echo "  help   - Show this help message"

.PHONY: all clean demo info help