# S32K312 Bootloader - S32DS Project Configuration

## Project Files Created:
- `.project` - Eclipse project definition
- `.cproject` - CDT C/C++ project configuration  
- `S32K312_Bootloader Debug.launch` - Debug configuration

## Build Configuration:
- **Target**: S32K312 (ARM Cortex-M7)
- **FPU**: fpv5-d16 (hard float)
- **Optimization**: -Os (size optimization)
- **Debug**: Full debug information (-g3)

## Memory Configuration:
- **Linker Script**: `linker/S32K312_bootloader.ld`
- **Flash**: 0x00000000 - 0x00007FFF (32KB bootloader region)
- **RAM**: 0x20000000 - 0x20001FFF (8KB bootloader RAM)

## Compiler Settings:
- **CPU**: cortex-m7  
- **Thumb mode**: Enabled
- **Float ABI**: hard
- **Data sections**: Enabled (for size optimization)
- **Function sections**: Enabled (for size optimization)

## Preprocessor Defines:
- `S32K312` - Target microcontroller
- `BOOTLOADER_BUILD` - Bootloader build flag
- `DEBUG` - Debug build flag

## Debugger Configuration:
- **Probe**: S32K3_EVB_OpenSDA
- **Interface**: SWD  
- **Speed**: 1000 kHz
- **Flash Erase**: Enabled
- **Flash Verify**: Enabled
- **Reset after flash**: Enabled
- **Halt at main**: Enabled