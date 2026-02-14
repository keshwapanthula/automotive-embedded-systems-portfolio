#!/usr/bin/env python3
"""
S32K312 UART Bootloader - Host Side Firmware Update Tool

This script communicates with the S32K312 bootloader via UART to:
- Erase application region
- Program new firmware
- Verify programming
- Jump to application

Usage:
    python firmware_update.py --port COM3 --file application.bin
    python firmware_update.py --port /dev/ttyUSB0 --file application.hex --format hex
"""

import serial
import struct
import time
import argparse
from pathlib import Path
from typing import Optional, List, Tuple
import sys

# Bootloader Protocol Constants
BL_FRAME_START_BYTE = 0xAA
BL_FRAME_END_BYTE = 0x55

# Commands
BL_CMD_SYNC = 0x01
BL_CMD_GET_VERSION = 0x02
BL_CMD_GET_ID = 0x03
BL_CMD_READ_MEMORY = 0x04
BL_CMD_WRITE_MEMORY = 0x05
BL_CMD_ERASE_SECTOR = 0x06
BL_CMD_ERASE_APP = 0x07
BL_CMD_JUMP_TO_APP = 0x08
BL_CMD_GET_STATUS = 0x09
BL_CMD_RESET = 0x0A

# Responses
BL_RSP_OK = 0x00
BL_RSP_ERROR = 0x01
BL_RSP_BUSY = 0x02
BL_RSP_INVALID_CMD = 0x03
BL_RSP_INVALID_ADDR = 0x04
BL_RSP_INVALID_SIZE = 0x05
BL_RSP_FLASH_ERROR = 0x06
BL_RSP_CRC_ERROR = 0x07

# Memory Layout
APP_START_ADDR = 0x00010000
APP_SIZE = 448 * 1024  # 448 KB

# Protocol Parameters
MAX_DATA_LENGTH = 128  # Maximum data bytes per packet
TIMEOUT_MS = 5000


class BootloaderError(Exception):
    """Bootloader communication error"""
    pass


class S32K312Bootloader:
    """S32K312 UART Bootloader Interface"""
    
    def __init__(self, port: str, baudrate: int = 115200, timeout: float = 5.0):
        """Initialize bootloader connection
        
        Args:
            port: Serial port name (e.g., 'COM3' or '/dev/ttyUSB0')
            baudrate: UART baud rate (default: 115200)
            timeout: Communication timeout in seconds
        """
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.ser: Optional[serial.Serial] = None
        
    def connect(self):
        """Open serial port connection"""
        try:
            self.ser = serial.Serial(
                port=self.port,
                baudrate=self.baudrate,
                bytesize=serial.EIGHTBITS,
                parity=serial.PARITY_NONE,
                stopbits=serial.STOPBITS_ONE,
                timeout=self.timeout
            )
            print(f"✓ Connected to {self.port} at {self.baudrate} baud")
        except serial.SerialException as e:
            raise BootloaderError(f"Failed to open {self.port}: {e}")
    
    def disconnect(self):
        """Close serial port connection"""
        if self.ser and self.ser.is_open:
            self.ser.close()
            print("✓ Disconnected")
    
    def _calculate_checksum(self, data: bytes) -> int:
        """Calculate simple sum checksum"""
        return sum(data) & 0xFF
    
    def _send_frame(self, command: int, data: bytes = b'') -> None:
        """Send protocol frame
        
        Args:
            command: Command byte
            data: Optional data bytes
        """
        if len(data) > 255:
            raise ValueError("Data length exceeds 255 bytes")
        
        # Build frame
        frame = bytearray()
        frame.append(BL_FRAME_START_BYTE)
        frame.append(command)
        frame.append(len(data))
        frame.extend(data)
        
        # Calculate checksum (command + length + data)
        checksum = (command + len(data) + self._calculate_checksum(data)) & 0xFF
        frame.append(checksum)
        frame.append(BL_FRAME_END_BYTE)
        
        # Send frame
        self.ser.write(frame)
        self.ser.flush()
    
    def _receive_frame(self) -> Tuple[int, int, bytes]:
        """Receive protocol frame
        
        Returns:
            Tuple of (command, response_code, data)
        """
        # Wait for START byte
        start_time = time.time()
        while True:
            byte = self.ser.read(1)
            if not byte:
                if time.time() - start_time > self.timeout:
                    raise BootloaderError("Timeout waiting for START byte")
                continue
            if byte[0] == BL_FRAME_START_BYTE:
                break
        
        # Read command
        command = self.ser.read(1)
        if not command:
            raise BootloaderError("Timeout reading command")
        
        # Read response code
        response = self.ser.read(1)
        if not response:
            raise BootloaderError("Timeout reading response")
        
        # Read length
        length_byte = self.ser.read(1)
        if not length_byte:
            raise BootloaderError("Timeout reading length")
        length = length_byte[0]
        
        # Read data
        data = self.ser.read(length) if length > 0 else b''
        if len(data) != length:
            raise BootloaderError(f"Incomplete data: expected {length}, got {len(data)}")
        
        # Read checksum
        checksum = self.ser.read(1)
        if not checksum:
            raise BootloaderError("Timeout reading checksum")
        
        # Read END byte
        end_byte = self.ser.read(1)
        if not end_byte or end_byte[0] != BL_FRAME_END_BYTE:
            raise BootloaderError("Invalid END byte")
        
        # Verify checksum
        calc_checksum = (command[0] + response[0] + length + self._calculate_checksum(data)) & 0xFF
        if calc_checksum != checksum[0]:
            raise BootloaderError("Checksum mismatch")
        
        return command[0], response[0], data
    
    def sync(self) -> bool:
        """Synchronize with bootloader"""
        try:
            self._send_frame(BL_CMD_SYNC)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK:
                print("✓ Synchronized with bootloader")
                return True
            else:
                print(f"✗ Sync failed: response code {resp}")
                return False
        except Exception as e:
            print(f"✗ Sync failed: {e}")
            return False
    
    def get_version(self) -> Optional[str]:
        """Get bootloader version"""
        try:
            self._send_frame(BL_CMD_GET_VERSION)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK and len(data) >= 2:
                version = f"{data[0]}.{data[1]}"
                print(f"✓ Bootloader version: {version}")
                return version
            return None
        except Exception as e:
            print(f"✗ Failed to get version: {e}")
            return None
    
    def get_chip_id(self) -> Optional[int]:
        """Get chip ID"""
        try:
            self._send_frame(BL_CMD_GET_ID)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK and len(data) >= 4:
                chip_id = struct.unpack('>I', data[:4])[0]
                print(f"✓ Chip ID: 0x{chip_id:08X}")
                return chip_id
            return None
        except Exception as e:
            print(f"✗ Failed to get chip ID: {e}")
            return None
    
    def erase_application(self) -> bool:
        """Erase entire application region"""
        print("Erasing application region...")
        try:
            self._send_frame(BL_CMD_ERASE_APP)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK:
                print("✓ Application erased successfully")
                return True
            else:
                print(f"✗ Erase failed: response code {resp}")
                return False
        except Exception as e:
            print(f"✗ Erase failed: {e}")
            return False
    
    def write_memory(self, address: int, data: bytes) -> bool:
        """Write data to memory
        
        Args:
            address: Target address
            data: Data to write
        """
        if len(data) > MAX_DATA_LENGTH:
            raise ValueError(f"Data length exceeds {MAX_DATA_LENGTH} bytes")
        
        # Build command data: [Address (4 bytes)] + [Data]
        cmd_data = struct.pack('>I', address) + data
        
        try:
            self._send_frame(BL_CMD_WRITE_MEMORY, cmd_data)
            cmd, resp, resp_data = self._receive_frame()
            
            return resp == BL_RSP_OK
        except Exception as e:
            print(f"✗ Write failed at 0x{address:08X}: {e}")
            return False
    
    def read_memory(self, address: int, length: int) -> Optional[bytes]:
        """Read data from memory
        
        Args:
            address: Source address
            length: Number of bytes to read
        """
        if length > MAX_DATA_LENGTH:
            length = MAX_DATA_LENGTH
        
        # Build command data: [Address (4 bytes)] + [Length (2 bytes)]
        cmd_data = struct.pack('>IH', address, length)
        
        try:
            self._send_frame(BL_CMD_READ_MEMORY, cmd_data)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK:
                return data
            return None
        except Exception as e:
            print(f"✗ Read failed at 0x{address:08X}: {e}")
            return None
    
    def jump_to_application(self) -> bool:
        """Jump to application code"""
        print("Jumping to application...")
        try:
            self._send_frame(BL_CMD_JUMP_TO_APP)
            cmd, resp, data = self._receive_frame()
            
            if resp == BL_RSP_OK:
                print("✓ Jumped to application")
                return True
            return False
        except Exception as e:
            print(f"✗ Jump failed: {e}")
            return False
    
    def program_firmware(self, firmware_data: bytes, start_address: int = APP_START_ADDR) -> bool:
        """Program firmware to flash
        
        Args:
            firmware_data: Binary firmware data
            start_address: Starting address (default: APP_START_ADDR)
        """
        total_bytes = len(firmware_data)
        num_packets = (total_bytes + MAX_DATA_LENGTH - 1) // MAX_DATA_LENGTH
        
        print(f"Programming {total_bytes} bytes in {num_packets} packets...")
        
        for i in range(num_packets):
            offset = i * MAX_DATA_LENGTH
            chunk = firmware_data[offset:offset + MAX_DATA_LENGTH]
            address = start_address + offset
            
            # Progress bar
            progress = (i + 1) * 100 // num_packets
            bar_length = 40
            filled = bar_length * progress // 100
            bar = '█' * filled + '░' * (bar_length - filled)
            print(f'\r[{bar}] {progress}% ({i+1}/{num_packets}) @ 0x{address:08X}', end='', flush=True)
            
            # Write chunk
            if not self.write_memory(address, chunk):
                print(f"\n✗ Programming failed at address 0x{address:08X}")
                return False
            
            # Small delay between packets
            time.sleep(0.01)
        
        print("\n✓ Programming completed successfully")
        return True
    
    def verify_firmware(self, firmware_data: bytes, start_address: int = APP_START_ADDR) -> bool:
        """Verify programmed firmware
        
        Args:
            firmware_data: Expected binary firmware data
            start_address: Starting address
        """
        total_bytes = len(firmware_data)
        num_packets = (total_bytes + MAX_DATA_LENGTH - 1) // MAX_DATA_LENGTH
        
        print(f"Verifying {total_bytes} bytes...")
        
        for i in range(num_packets):
            offset = i * MAX_DATA_LENGTH
            expected_chunk = firmware_data[offset:offset + MAX_DATA_LENGTH]
            address = start_address + offset
            
            # Progress bar
            progress = (i + 1) * 100 // num_packets
            bar_length = 40
            filled = bar_length * progress // 100
            bar = '█' * filled + '░' * (bar_length - filled)
            print(f'\r[{bar}] {progress}% ({i+1}/{num_packets}) @ 0x{address:08X}', end='', flush=True)
            
            # Read and verify
            read_chunk = self.read_memory(address, len(expected_chunk))
            
            if read_chunk != expected_chunk:
                print(f"\n✗ Verification failed at address 0x{address:08X}")
                return False
            
            time.sleep(0.01)
        
        print("\n✓ Verification completed successfully")
        return True


def load_binary_file(file_path: Path) -> bytes:
    """Load binary firmware file"""
    with open(file_path, 'rb') as f:
        return f.read()


def load_hex_file(file_path: Path) -> bytes:
    """Load Intel HEX firmware file"""
    # Simple Intel HEX parser
    data = bytearray([0xFF] * APP_SIZE)  # Fill with 0xFF
    base_addr = 0
    
    with open(file_path, 'r') as f:
        for line in f:
            line = line.strip()
            if not line.startswith(':'):
                continue
            
            # Parse hex line
            byte_count = int(line[1:3], 16)
            address = int(line[3:7], 16)
            record_type = int(line[7:9], 16)
            
            if record_type == 0x00:  # Data record
                for i in range(byte_count):
                    byte_val = int(line[9 + i*2:11 + i*2], 16)
                    offset = base_addr + address + i - APP_START_ADDR
                    if 0 <= offset < APP_SIZE:
                        data[offset] = byte_val
            elif record_type == 0x04:  # Extended Linear Address
                base_addr = int(line[9:13], 16) << 16
    
    # Trim trailing 0xFF bytes
    while data and data[-1] == 0xFF:
        data.pop()
    
    return bytes(data)


def main():
    parser = argparse.ArgumentParser(description='S32K312 UART Bootloader - Firmware Update Tool')
    parser.add_argument('--port', required=True, help='Serial port (e.g., COM3 or /dev/ttyUSB0)')
    parser.add_argument('--file', required=True, help='Firmware file path')
    parser.add_argument('--format', choices=['bin', 'hex'], default='bin', help='Firmware file format')
    parser.add_argument('--baudrate', type=int, default=115200, help='UART baud rate')
    parser.add_argument('--no-erase', action='store_true', help='Skip erase step')
    parser.add_argument('--no-verify', action='store_true', help='Skip verification')
    parser.add_argument('--no-jump', action='store_true', help='Skip jumping to application')
    
    args = parser.parse_args()
    
    # Load firmware file
    firmware_path = Path(args.file)
    if not firmware_path.exists():
        print(f"✗ File not found: {firmware_path}")
        sys.exit(1)
    
    print(f"Loading firmware from {firmware_path}...")
    try:
        if args.format == 'hex':
            firmware_data = load_hex_file(firmware_path)
        else:
            firmware_data = load_binary_file(firmware_path)
        
        print(f"✓ Loaded {len(firmware_data)} bytes")
    except Exception as e:
        print(f"✗ Failed to load firmware: {e}")
        sys.exit(1)
    
    # Connect to bootloader
    bootloader = S32K312Bootloader(args.port, args.baudrate)
    
    try:
        bootloader.connect()
        
        # Synchronize
        if not bootloader.sync():
            print("✗ Failed to synchronize with bootloader")
            print("  Make sure:")
            print("  1. Boot pin (PTD15) is held LOW (connected to GND)")
            print("  2. UART connections are correct (PTA2=TX, PTA3=RX)")
            print("  3. S32K312 is powered and reset")
            sys.exit(1)
        
        # Get version and chip ID
        bootloader.get_version()
        bootloader.get_chip_id()
        
        # Erase application
        if not args.no_erase:
            if not bootloader.erase_application():
                print("✗ Erase failed")
                sys.exit(1)
        
        # Program firmware
        if not bootloader.program_firmware(firmware_data):
            print("✗ Programming failed")
            sys.exit(1)
        
        # Verify firmware
        if not args.no_verify:
            if not bootloader.verify_firmware(firmware_data):
                print("✗ Verification failed")
                sys.exit(1)
        
        # Jump to application
        if not args.no_jump:
            bootloader.jump_to_application()
        
        print("\n✓ Firmware update completed successfully!")
        
    except KeyboardInterrupt:
        print("\n✗ Interrupted by user")
        sys.exit(1)
    except Exception as e:
        print(f"\n✗ Error: {e}")
        sys.exit(1)
    finally:
        bootloader.disconnect()


if __name__ == '__main__':
    main()
