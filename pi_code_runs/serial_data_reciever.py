import serial 
import time

ser = None

port = "COM14"
baudrate = 115200
serial_timeout = 0


while ser is None :
    try :
        ser = serial.Serial(port, baudrate, timeout=serial_timeout)

    except serial.SerialException as e:
        print(f"Serial Exception: {e}")
        print("Retrying in 1 seconds...")
        time.sleep(1)
print("connected to " + port)

while True:
    serial_data = ser.readline().decode(errors="replace").strip().split(',')
    time.sleep(0.001)
    for i in range(len(serial_data)):
        print(serial_data[i] , end=" ")
       
    print()
