#!/usr/bin/env python3
"""
S32K312 Bootloader Serial Monitor
Real-time monitoring of bootloader debug output
"""

import serial
import sys
import time
from datetime import datetime

def main():
    print("=" * 50)
    print("S32K312 Bootloader Serial Monitor")
    print("=" * 50)
    print()
    
    # Serial configuration
    port = "COM7"
    baudrate = 115200
    
    print(f"Port: {port}")
    print(f"Baud Rate: {baudrate}")
    print(f"Format: 8N1 (8 data bits, No parity, 1 stop bit)")
    print()
    
    try:
        # Open serial connection
        ser = serial.Serial(
            port=port,
            baudrate=baudrate,
            bytesize=serial.EIGHTBITS,
            parity=serial.PARITY_NONE,
            stopbits=serial.STOPBITS_ONE,
            timeout=1
        )
        
        print(f"✓ Connected to {port}")
        print("✓ Monitoring bootloader output...")
        print("✓ Press Ctrl+C to stop")
        print()
        print("-" * 50)
        print("BOOTLOADER OUTPUT:")
        print("-" * 50)
        
        # Monitor serial output
        while True:
            try:
                # Read data from serial
                if ser.in_waiting > 0:
                    data = ser.readline().decode('utf-8', errors='ignore').strip()
                    if data:
                        timestamp = datetime.now().strftime("%H:%M:%S.%f")[:-3]
                        print(f"[{timestamp}] {data}")
                
                time.sleep(0.01)  # Small delay to prevent high CPU usage
                
            except KeyboardInterrupt:
                print()
                print("-" * 50)
                print("✓ Monitoring stopped by user")
                break
            except Exception as e:
                print(f"Error reading serial data: {e}")
                break
                
    except serial.SerialException as e:
        print(f"✗ Error opening serial port {port}: {e}")
        print()
        print("Troubleshooting:")
        print("1. Check if COM7 is the correct port")
        print("2. Ensure no other application is using COM7")
        print("3. Verify USB-Serial adapter is connected")
        print("4. Try different port or restart device")
        return 1
        
    except Exception as e:
        print(f"✗ Unexpected error: {e}")
        return 1
        
    finally:
        try:
            ser.close()
            print("✓ Serial port closed")
        except:
            pass
    
    return 0

if __name__ == "__main__":
    sys.exit(main())