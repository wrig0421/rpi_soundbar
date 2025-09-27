import smbus
import time
bus_number = 1
bus = smbus.SMBus(bus_number)

print(f"Scanning I2C bus {bus_number} for devices...")
found_devices = []
for address in range(0x03, 0x78):
    try:
        bus.read_byte(address)
        found_devices.append(hex(address))

    except Exception:
        pass

print(f"Found I2C devices at addresses: {', '.join(found_devices)}")