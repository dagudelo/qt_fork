import socket
import time

def get_ip_address():
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.connect(("8.8.8.8", 80))  # Connect to a public DNS server to get local IP
        ip_address = s.getsockname()[0]
        s.close()
        return ip_address
    except Exception as e:
        print(f"Could not get IP address: {e}")
        return "0.0.0.0" # Return a default if IP cannot be obtained

print("Raspberry Pi IP Address Provider (not an I2C slave)")
print("This script gets the IP address and prints it. It does NOT act as an I2C slave.")
print("To make a Raspberry Pi act as a true I2C slave, more advanced kernel-level setup is required.")

while True:
    current_ip = get_ip_address()
    # The IP address string, null-terminated, as expected by the ESP32
    ip_string_for_esp32 = current_ip + '\0'
    
    print(f"Current IP for ESP32 (conceptual): '{ip_string_for_esp32}' (length: {len(ip_string_for_esp32)} bytes)")
    time.sleep(5) # Update IP every 5 seconds