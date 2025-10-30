import serial
import serial.tools.list_ports
import matplotlib.pyplot as plt
from collections import deque
import re


def find_esp32_port():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if "ACM" in port.device or "USB" in port.device:
            return port.device
    raise Exception("ESP32 not found. Check USB connection.")

PORT = find_esp32_port()
BAUD = 115200
print(f"📡 Connected to {PORT}")


ser = serial.Serial(PORT, BAUD)


plt.ion()
fig, ax = plt.subplots()
data = deque(maxlen=100)
line, = ax.plot([], [], '-o')

ax.set_xlabel("Sample")
ax.set_ylabel("Sensor Value")
ax.set_ylim(-10, 10)   
ax.grid(True)


while True:
    try:
        line_data = ser.readline().decode('utf-8', errors='ignore').strip()

      
        match = re.search(r"[-+]?\d*\.\d+|\d+", line_data)
        if match:
            value = float(match.group(0))
            data.append(value)

            line.set_data(range(len(data)), list(data))
            ax.set_xlim(0, len(data))
            plt.pause(0.01)
        else:
            continue  

    except KeyboardInterrupt:
        print("\n🛑 Stopped by user.")
        break
    except Exception as e:
        print("Error:", e)
