import serial
import time

ser = serial.Serial('COM8', 9600)
time.sleep(2) 

print("Waiting...\n")

packet_count = 0
while True:
    if ser.read(1) == b'\xAA':
        length = ser.read(1)[0]
        payload = ser.read(length)
        checksum_rx = ser.read(1)[0]
        end_byte = ser.read(1)
        
        if end_byte != b'\x55':
            print(f"ERROR: Invalid end byte (0x{end_byte[0]:02X})")
            continue
        
        #checksum
        total = sum(payload) + checksum_rx
        valid = (total & 0xFF) == 0xFF
        
        packet_count += 1
        print(f"Packet #{packet_count}")
        print(f"Data: {' '.join(f'0x{b:02X}' for b in payload)}")
        print(f"Random[8]=0x{payload[8]:02X} | Random[9]=0x{payload[9]:02X}")
        print(f"Checksum: 0x{checksum_rx:02X} | Total: 0x{total & 0xFF:02X} | {'✓ VALID' if valid else '✗ ERROR'}")
        print("-" * 60)