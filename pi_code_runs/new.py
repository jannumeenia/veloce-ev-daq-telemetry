import PySimpleGUI as sg
from PySimpleGUI.PySimpleGUI import ProgressBar

import serial
import time

from datetime import datetime
import os
import csv

log_directory = "C:\\Users\\jannu\\Desktop\\test"

ser = None
port0 = "COM13"
port1 = "COM14"
ports = ["COM66", "COM14", "COM13"]  # Add other ports if needed
retries=10
baudrate = 115200                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
serial_timeout = 0.01

for _ in range(retries):
    for port in ports:
        try :

            ser = serial.Serial(port, baudrate, timeout=serial_timeout)


        except serial.SerialException as e:
        # ser = serial.Serial(port1, baudrate, timeout=serial_timeout)
           ser.close()
           print(f"Serial Exception: {e}")
        # print("Retrying in 1 seconds...")
        time.sleep(1)

# os.chmod(port, 0o666)  # Grant read/write to everyone/ # for unix baswd ui
# for _ in range(retries):
#     for port in ports:
#         try:
#             ser = serial.Serial(port, baudrate, timeout=serial_timeout)
#             print(f"Connected to {port}")
#         except serial.SerialException as e:
#             print(f"Failed to connect on {port}: {e}")
#     print(f"Retrying in 1 seconds...")
#     time.sleep(1)
# raise RuntimeError("Failed to connect to any serial port 
# after retries.")
# print("connected to esp")

os.makedirs(log_directory, exist_ok=True)
current_datetime = datetime.now().strftime('%Y-%m-%d_%H-%M-%S')
filename = f'{log_directory}/log_{current_datetime}.csv'
csv_file = open(filename, 'w', newline='',encoding="utf-8")
csv_writer = csv.writer(csv_file)


layout = [
    [sg.Text('', size=(1, 1), font=('Helvetica', 30), justification='left', key='top_left_blank', background_color='black', text_color='white'),
     ProgressBar(7000, orientation='h', size=(60, 70), key='motor_rpm_bar', bar_color=('#6924ad', 'black'))
     ],




    [sg.Text('       0', size=(5, 1), font=('Helvetica', 12), justification='left', key='rpm_scale0', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale1', background_color='black', text_color='white'),
     sg.Text('1', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale2', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale3', background_color='black', text_color='white'),
     sg.Text('2', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale4', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale5', background_color='black', text_color='white'),
     sg.Text('3', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale6', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale7', background_color='black', text_color='white'),
     sg.Text('4', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale8', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale9', background_color='black', text_color='white'),
     sg.Text('5', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale10', background_color='black', text_color='white'),
     sg.Text('||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale11', background_color='black', text_color='white'),
     sg.Text('6', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale12', background_color='black', text_color='white'),
     sg.Text('|||||||||||||||||||||||', size=(8, 1), font=('Helvetica', 10), justification='left', key='rpm_scale13', background_color='black', text_color='white'),
     sg.Text('7', size=(1, 1), font=('Helvetica', 12), justification='left', key='rpm_scale12', background_color='black', text_color='white'),
     sg.Text('|||||||||||', size=(5, 1), font=('Helvetica', 10), justification='left', key='rpm_scale13', background_color='black', text_color='white'),
     ],




    [
        sg.Text('', size=(4, 1), font=('Helvetica', 12), justification='center', key='', background_color='black', text_color='#6924ad'),
    ],




    [
        sg.Text('', size=(2, 1), font=('Helvetica', 25), justification='center', key='', background_color='black', text_color='#6924ad'),
        sg.Text('', size=(2, 1), font=('Helvetica', 30), justification='center', key='wheel_speed', background_color='black', text_color='grey'),
        sg.Text('kmph', size=(4, 1), font=('Helvetica', 15), justification='center', key='wheel_speed_kmph', background_color='black', text_color='grey'),
        sg.Text('', size=(3, 1), font=('Helvetica', 15), justification='center', key='', background_color='black', text_color='#6924ad'),
        sg.Text('', size=(4, 1), font=('Helvetica', 112), justification='center', key='motor_rpm', background_color='black', text_color='red'),
        sg.Text('', size=(2, 1), font=('Helvetica', 12), justification='center', key='hv_blank', background_color='black', text_color='black'),
        sg.Text('', size=(5, 1), font=('Helvetica', 42), justification='center', key='pack_hv', background_color='black', text_color='lightblue'),
        sg.Text('⚡', size=(1, 1), font=('Helvetica', 35), justification='center', key='hv_bolt_symbol', background_color='black', text_color='blue')
    ],




    [
        sg.Text('', size=(4, 1), font=('Helvetica', 8), justification='center', key='', background_color='black', text_color='#6924ad'),
    ],




    [sg.Text('', size=(4, 1), font=('Helvetica', 30), justification='right', key='pack_lv_supply', background_color='black', text_color='lightpink'),
     sg.Text('V️', size=(5, 1), font=('Helvetica', 20), justification='left', key='', background_color='black', text_color='white'),
     sg.Text('', size=(8, 1), font=('Helvetica', 20), justification='center', key='', background_color='black', text_color='black'),
     sg.Text('', size=(4, 1), font=('Helvetica', 20), justification='center', key='odo', background_color='black', text_color='white'),
     sg.Text('km', size=(3, 1), font=('Helvetica', 15), justification='left', key='', background_color='black', text_color='white'),
     sg.Text('', size=(7, 1), font=('Helvetica', 20), justification='center', key='', background_color='black', text_color='black'),
     sg.Text('⚙️', size=(2, 1), font=('Helvetica', 20), justification='left', key='motor_temperature_emoji', background_color='black', text_color='lightyellow'),
     sg.Text('', size=(4, 1), font=('Helvetica', 35), justification='left', key='motor_temp', background_color='black', text_color='lightyellow'),
     sg.Text('℃', size=(2, 1), font=('Helvetica', 22), justification='left', key='motor_temperature_celcious', background_color='black', text_color='lightyellow')
     ],




    [sg.Text('', size=(5, 1), font=('Helvetica', 30), justification='right', key='pack_low_cell', background_color='black', text_color='orange'),
     sg.Text('V️', size=(1, 1), font=('Helvetica', 20), justification='left', key='motor_temperature_emoji', background_color='black', text_color='white'),
     sg.Text('', size=(2, 1), font=('Helvetica', 10), justification='bottom', key='pack_low_cell_id', background_color='black', text_color='white'),    
     sg.Text('', size=(7, 1), font=('Helvetica', 20), justification='center', key='', background_color='black', text_color='black'),
     sg.Text('#NEVER GIVEUP', size=(15, 1), font=('Helvetica', 15), justification='left', key='', background_color='black', text_color='grey'),
     sg.Text('', size=(32, 1), font=('Helvetica', 5), justification='center', key='', background_color='black', text_color='black'),
     sg.Text('', size=(4, 1), font=('Helvetica', 35), justification='left', key='pack_temp', background_color='black', text_color='lightyellow'),
     #sg.Text('🔋', size=(1, 1), font=('Helvetica', 45), justification='left', key='hvbattery_temperature_emoji', background_color='black', text_color='white'),
     sg.Text('℃', size=(2, 1), font=('Helvetica', 22), justification='left', key='hvbattery_temperature_celcious', background_color='black', text_color='lightyellow'),
     ],




    [sg.Text('', size=(5, 1), font=('Helvetica', 30), justification='right', key='pack_high_cell', background_color='black', text_color='lightgreen'),
     sg.Text('V️', size=(1, 1), font=('Helvetica', 20), justification='left', key='motor_temperature_emoji', background_color='black', text_color='white'),
     sg.Text('', size=(2, 1), font=('Helvetica', 10), justification='bottom', key='pack_high_cell_id', background_color='black', text_color='white'),    
     sg.Text('', size=(60, 1), font=('Helvetica', 15), justification='right', key='status', background_color='black', text_color='white'),
     ],
]





window = sg.Window('Car Dashboard Panel', layout, no_titlebar=True, finalize=True, size=(800, 480), background_color='black')

motor_rpm = 0
print(ser.in_waiting)
ser.reset_input_buffer()
try:
    while True:
        print(ser.in_waiting)
        if ser.in_waiting >0:
            serial_data = ser.readline().decode(errors="replace").strip().split(',')
            if len(serial_data) >11:
                print(serial_data)
                if serial_data[0].isdigit():
                    motor_rpm = int(serial_data[0])
                    window['motor_rpm'].update(motor_rpm)
                    window['motor_rpm_bar'].update(motor_rpm)

                window['motor_temp'].update(serial_data[1])

                window['pack_hv'].update(serial_data[2])

                window['pack_temp'].update(serial_data[3])

                window['pack_high_cell'].update(serial_data[6])

                window['pack_low_cell'].update(serial_data[7])

                window['pack_high_cell_id'].update(serial_data[8])

                window['pack_low_cell_id'].update(serial_data[9])

                if serial_data[10].isdigit():
                    pack_fault = int(serial_data[10])

                window['pack_lv_supply'].update(serial_data[11])
               
                now = datetime.now()
                date = now.strftime('%Y-%m-%d')
                time_str = now.strftime('%H:%M:%S')
                milliseconds = f"{now.microsecond // 1000:03d}"
                row = [date, time_str, milliseconds] + serial_data
                csv_writer.writerow(row)    
                csv_file.flush()
                os.fsync(csv_file.fileno())

#     window.refresh()
except KeyboardInterrupt:
    print("Exiting program...")
finally:

    if csv_file:
        csv_file.close()
    if ser:
        ser.close()
    window.close()
    time.sleep(2)
    os.system("python C:\\Users\\jannu\\Desktop\\pi_code_runs\\new.py")

