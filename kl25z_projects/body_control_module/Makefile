# KL25Z Body Control Module Makefile
# Builds automotive BCM firmware for Freedom KL25Z board

# Target configuration
TARGET = kl25z_bcm
MCU = MKL25Z128VLK4
ARCH = cortex-m0plus

# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
OBJDUMP = $(PREFIX)objdump
SIZE = $(PREFIX)size
GDB = $(PREFIX)gdb

# Directories
SRC_DIR = src
BUILD_DIR = build
CMSIS_DIR = CMSIS

# Source files
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/startup_kl25z.c

# Include paths
INCLUDES = -I$(CMSIS_DIR)/Include
INCLUDES += -I$(CMSIS_DIR)/Device/Include

# Compiler flags
CFLAGS = -mcpu=$(ARCH) -mthumb -mfloat-abi=soft
CFLAGS += -std=c99 -Wall -Wextra -Werror
CFLAGS += -O2 -g3
CFLAGS += -DMKL25Z4
CFLAGS += -DARM_MATH_CM0PLUS
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -fno-builtin-printf

# Linker flags  
LDFLAGS = -mcpu=$(ARCH) -mthumb -mfloat-abi=soft
LDFLAGS += -specs=nano.specs -specs=nosys.specs  
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,--print-memory-usage
LDFLAGS += -T$(MCU).ld

# Build targets
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
BINARY = $(BUILD_DIR)/$(TARGET).bin
HEX = $(BUILD_DIR)/$(TARGET).hex
ELF = $(BUILD_DIR)/$(TARGET).elf
MAP = $(BUILD_DIR)/$(TARGET).map

# Default target
all: $(BINARY) $(HEX)
	@echo "Build complete!"
	@echo "Files generated:"
	@echo "  $(ELF)"
	@echo "  $(BINARY)" 
	@echo "  $(HEX)"
	@$(SIZE) $(ELF)

# Create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

# Link ELF file
$(ELF): $(OBJECTS)
	@echo "Linking $@..."
	@$(CC) $(OBJECTS) $(LDFLAGS) -Wl,-Map=$(MAP) -o $@

# Generate binary
$(BINARY): $(ELF)
	@echo "Creating binary $@..."
	@$(OBJCOPY) -O binary $< $@

# Generate Intel HEX
$(HEX): $(ELF)
	@echo "Creating HEX $@..."
	@$(OBJCOPY) -O ihex $< $@

# Flash to board using OpenOCD
flash: $(BINARY)
	@echo "Flashing $(TARGET) to KL25Z board..."
	openocd -f interface/cmsis-dap.cfg -f target/kl25z.cfg \
		-c "program $(BINARY) 0x00000000 verify reset exit"

# Flash using mbed drag-and-drop (if board appears as USB drive)
flash-mbed: $(BINARY)
	@echo "Copy $(BINARY) to KL25Z USB drive (drag-and-drop flashing)"
	@echo "The board should appear as 'MBED' or 'KL25Z' USB drive"
	@if exist "E:\\" copy $(BINARY) E:\firmware.bin
	@if exist "F:\\" copy $(BINARY) F:\firmware.bin  
	@if exist "G:\\" copy $(BINARY) G:\firmware.bin

# Debug with GDB
debug: $(ELF)
	@echo "Starting GDB debug session..."
	openocd -f interface/cmsis-dap.cfg -f target/kl25z.cfg &
	$(GDB) $(ELF) -ex "target extended-remote :3333" -ex "monitor reset init"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILD_DIR)

# Show memory usage
size: $(ELF)
	@$(SIZE) $(ELF)
	@$(SIZE) -A $(ELF)

# Disassemble
disasm: $(ELF)
	@$(OBJDUMP) -d $(ELF) > $(BUILD_DIR)/$(TARGET).lst
	@echo "Disassembly saved to $(BUILD_DIR)/$(TARGET).lst"

# Help
help:
	@echo "Available targets:"
	@echo "  all       - Build all output files"
	@echo "  flash     - Flash binary to board using OpenOCD"  
	@echo "  flash-mbed- Flash using mbed drag-and-drop"
	@echo "  debug     - Start GDB debug session"
	@echo "  clean     - Remove build artifacts"
	@echo "  size      - Show memory usage"
	@echo "  disasm    - Generate disassembly listing"
	@echo ""
	@echo "Quick start:"
	@echo "  make all flash"

# Include dependency files
-include $(OBJECTS:.o=.d)

.PHONY: all flash flash-mbed debug clean size disasm help