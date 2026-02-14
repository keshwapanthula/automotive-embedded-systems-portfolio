# TM4C123 LaunchPad Makefile
# ARM Cortex-M4F Build System
# Requires: ARM GCC toolchain

# Project configuration
PROJECT = tm4c123_demo
TARGET = tm4c123gh6pm

# Toolchain configuration
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)as
LD = $(PREFIX)ld
OBJCOPY = $(PREFIX)objcopy
OBJDUMP = $(PREFIX)objdump
SIZE = $(PREFIX)size
GDB = $(PREFIX)gdb

# TivaWare paths (adjust based on your installation)
TIVAWARE_ROOT = C:/ti/TivaWare_C_Series-2.2.0.295
TIVAWARE_INC = $(TIVAWARE_ROOT)
TIVAWARE_LIB = $(TIVAWARE_ROOT)/driverlib/gcc

# Include directories
INCLUDES = -I$(TIVAWARE_INC)

# Compiler flags
CFLAGS = -g -O2 -Wall -Wextra
CFLAGS += -mcpu=cortex-m4
CFLAGS += -mthumb
CFLAGS += -mfloat-abi=hard
CFLAGS += -mfpu=fpv4-sp-d16
CFLAGS += -ffunction-sections
CFLAGS += -fdata-sections
CFLAGS += -std=c99
CFLAGS += -DPART_TM4C123GH6PM
CFLAGS += -DTARGET_IS_TM4C123_RB1
CFLAGS += $(INCLUDES)

# Linker flags
LDFLAGS = -T $(PROJECT).ld
LDFLAGS += -mcpu=cortex-m4
LDFLAGS += -mthumb
LDFLAGS += -mfloat-abi=hard
LDFLAGS += -mfpu=fpv4-sp-d16
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,--print-memory-usage

# Libraries
LIBS = -L$(TIVAWARE_LIB) -ldriver -lm -lc -lgcc

# Source files
SOURCES = $(PROJECT).c
SOURCES += startup_gcc.c

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(PROJECT).bin $(PROJECT).elf size

# Compile C source files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Link the executable
$(PROJECT).elf: $(OBJECTS)
	@echo "Linking $(PROJECT).elf..."
	$(CC) $(LDFLAGS) $(OBJECTS) $(LIBS) -o $@

# Create binary file
$(PROJECT).bin: $(PROJECT).elf
	@echo "Creating $(PROJECT).bin..."
	$(OBJCOPY) -O binary $< $@

# Create hex file
$(PROJECT).hex: $(PROJECT).elf
	@echo "Creating $(PROJECT).hex..."
	$(OBJCOPY) -O ihex $< $@

# Show size information
size: $(PROJECT).elf
	@echo ""
	@echo "Memory usage:"
	$(SIZE) $(PROJECT).elf

# Disassemble
disasm: $(PROJECT).elf
	$(OBJDUMP) -d $(PROJECT).elf > $(PROJECT).dis

# Flash using lm4flash (if available)
flash: $(PROJECT).bin
	@echo "Flashing to TM4C123..."
	lm4flash $(PROJECT).bin

# Flash using OpenOCD
flash-openocd: $(PROJECT).bin
	openocd -f board/ek-tm4c123gxl.cfg -c "program $(PROJECT).bin reset exit 0x00000000"

# Debug with GDB (requires OpenOCD running)
debug:
	$(GDB) $(PROJECT).elf

# Clean build artifacts
clean:
	@echo "Cleaning..."
	rm -f *.o *.elf *.bin *.hex *.dis *.map

# Create project directory structure
setup:
	@echo "Setting up TM4C123 project structure..."
	mkdir -p src inc build docs

# Help target
help:
	@echo "TM4C123 LaunchPad Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all       - Build project (default)"
	@echo "  clean     - Remove build artifacts"
	@echo "  flash     - Flash binary using lm4flash"
	@echo "  flash-openocd - Flash using OpenOCD"
	@echo "  debug     - Start GDB debug session"
	@echo "  disasm    - Generate disassembly"
	@echo "  size      - Show memory usage"
	@echo "  setup     - Create project structure"
	@echo "  help      - Show this help"
	@echo ""
	@echo "Requirements:"
	@echo "  - ARM GCC toolchain"
	@echo "  - TivaWare library (update TIVAWARE_ROOT path)"
	@echo "  - lm4flash or OpenOCD for flashing"

# Install dependencies (Windows)
install-deps:
	@echo "Installing TM4C123 development dependencies..."
	@echo "1. Download ARM GCC toolchain from: https://developer.arm.com/downloads/-/gnu-rm"
	@echo "2. Download TivaWare from: https://www.ti.com/tool/SW-TM4C"
	@echo "3. Install lm4flash: https://github.com/utzig/lm4tools"
	@echo "4. Update TIVAWARE_ROOT path in this Makefile"

.PHONY: all clean flash flash-openocd debug disasm size setup help install-deps