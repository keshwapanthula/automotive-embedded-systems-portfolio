# Makefile for S32K312 UART Bootloader
# Target: S32K312 ARM Cortex-M7
# Toolchain: GNU ARM Embedded Toolchain

##################################################################################################
# Build Configuration
##################################################################################################

PROJECT_NAME = S32K312_Bootloader
TARGET = $(PROJECT_NAME)

# Build directory
BUILD_DIR = build

# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)gcc -x assembler-with-cpp
CP = $(PREFIX)objcopy
SZ = $(PREFIX)size
HEX = $(CP) -O ihex
BIN = $(CP) -O binary -S

##################################################################################################
# MCU Configuration
##################################################################################################

# MCU specific settings for S32K312
CPU = -mcpu=cortex-m7
FPU = -mfpu=fpv5-d16
FLOAT-ABI = -mfloat-abi=hard

# MCU definition
MCU = $(CPU) -mthumb $(FPU) $(FLOAT-ABI)

##################################################################################################
# Directories and Sources
##################################################################################################

# Source files
C_SOURCES = \
Bootloader_main.c \
S32K312_Bootloader_Config.c \
Bootloader.c \
Bootloader_Protocol.c \
S32K312_Uart.c

# Include directories
INCLUDES = \
-I. \
-I$(CMSIS_DIR)/Include \
-I$(CMSIS_DEVICE_DIR)/Include

# CMSIS directories (adjust paths as needed)
CMSIS_DIR = ../../../CMSIS/Core
CMSIS_DEVICE_DIR = ../../../CMSIS/Device/S32K3

##################################################################################################
# Compiler Flags
##################################################################################################

# Compile flags
ASFLAGS = $(MCU) $(AS_DEFS) $(AS_INCLUDES) $(OPT) -Wall -fdata-sections -ffunction-sections

CFLAGS = $(MCU) $(C_DEFS) $(INCLUDES) $(OPT) -Wall -Wextra -fdata-sections -ffunction-sections

# Debug flags
ifeq ($(DEBUG), 1)
CFLAGS += -g -gdwarf-2
endif

# Generate dependency information
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)"

# Optimization level
OPT = -Os

# C defines
C_DEFS = \
-DS32K312 \
-DCORTEX_M7 \
-DBOOTLOADER_BUILD

##################################################################################################
# Linker Configuration
##################################################################################################

# Linker script
LDSCRIPT = linker/S32K312_bootloader.ld

# Linker flags
LDFLAGS = $(MCU) -specs=nano.specs -T$(LDSCRIPT) $(LIBDIR) $(LIBS) -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections

# Default libraries
LIBS = -lc -lm -lnosys
LIBDIR =

##################################################################################################
# Build Targets
##################################################################################################

# List of objects
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
vpath %.c $(sort $(dir $(C_SOURCES)))

# Default target
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

# Build object files from C sources
$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR) 
	$(CC) -c $(CFLAGS) -Wa,-a,-ad,-alms=$(BUILD_DIR)/$(notdir $(<:.c=.lst)) $< -o $@

# Link object files to create ELF
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

# Create HEX file from ELF
$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf | $(BUILD_DIR)
	$(HEX) $< $@

# Create BIN file from ELF  
$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf | $(BUILD_DIR)
	$(BIN) $< $@

# Create build directory
$(BUILD_DIR):
	mkdir -p $@

##################################################################################################
# Programming Targets  
##################################################################################################

# Flash bootloader using J-Link (adjust path as needed)
flash: $(BUILD_DIR)/$(TARGET).hex
	@echo "Flashing S32K312 Bootloader..."
	JLinkExe -device S32K312 -if SWD -speed 4000 -autoconnect 1 -CommanderScript flash_bootloader.jlink

# Flash using OpenOCD (alternative)
flash_openocd: $(BUILD_DIR)/$(TARGET).elf
	openocd -f interface/cmsis-dap.cfg -f target/s32k3xx.cfg \
	-c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"

# Create J-Link flash script
flash_script:
	@echo "Creating J-Link flash script..."
	@echo "r" > flash_bootloader.jlink
	@echo "loadfile $(BUILD_DIR)/$(TARGET).hex" >> flash_bootloader.jlink
	@echo "r" >> flash_bootloader.jlink
	@echo "g" >> flash_bootloader.jlink
	@echo "qc" >> flash_bootloader.jlink

##################################################################################################
# Debugging Targets
##################################################################################################

# Start GDB debug session with J-Link
debug: $(BUILD_DIR)/$(TARGET).elf
	arm-none-eabi-gdb -tui $(BUILD_DIR)/$(TARGET).elf

# Start J-Link GDB Server (run in separate terminal)
gdbserver:
	JLinkGDBServer -device S32K312 -if SWD -speed 4000

##################################################################################################
# Utility Targets
##################################################################################################

# Clean build artifacts
clean:
	-rm -fR $(BUILD_DIR)
	-rm -f flash_bootloader.jlink

# Show size information
size: $(BUILD_DIR)/$(TARGET).elf
	$(SZ) --format=berkeley $(BUILD_DIR)/$(TARGET).elf

# Generate disassembly
disasm: $(BUILD_DIR)/$(TARGET).elf
	$(PREFIX)objdump -h -S $(BUILD_DIR)/$(TARGET).elf > $(BUILD_DIR)/$(TARGET).list

# Generate memory map
memmap: $(BUILD_DIR)/$(TARGET).elf
	$(PREFIX)nm -n -S $(BUILD_DIR)/$(TARGET).elf > $(BUILD_DIR)/$(TARGET).nm

# Show help
help:
	@echo "Available targets:"
	@echo "  all        - Build bootloader (default)"
	@echo "  clean      - Remove build artifacts" 
	@echo "  flash      - Flash bootloader to S32K312 (J-Link)"
	@echo "  flash_openocd - Flash using OpenOCD"
	@echo "  debug      - Start GDB debug session"
	@echo "  gdbserver  - Start J-Link GDB Server" 
	@echo "  size       - Show memory usage"
	@echo "  disasm     - Generate disassembly listing"
	@echo "  memmap     - Generate memory map"
	@echo "  help       - Show this help"

##################################################################################################
# Dependencies
##################################################################################################

# Include dependency files
-include $(wildcard $(BUILD_DIR)/*.d)

# Phony targets
.PHONY: all clean flash flash_openocd debug gdbserver size disasm memmap help flash_script

##################################################################################################
# Build Information
##################################################################################################

# Display build configuration
$(info Building $(PROJECT_NAME) for S32K312)
$(info Optimization: $(OPT))
$(info MCU: $(MCU))

# Target verification
check:
	@echo "Project: $(PROJECT_NAME)"
	@echo "Target MCU: S32K312" 
	@echo "Toolchain: $(CC)"
	@echo "Sources: $(C_SOURCES)"
	@echo "Build Dir: $(BUILD_DIR)"
	@echo "Linker Script: $(LDSCRIPT)"