import serial
import time
from datetime import datetime
import os
import csv
import PySimpleGUI as sg
from PySimpleGUI.PySimpleGUI import ProgressBar
import gc
import threading




motor_rpm = 0
motor_temp = 0
pack_hv = 0
pack_temp = 0
pack_current_adc2 = 0
pack_high_cell = 0
pack_low_cell = 0
pack_high_cell_id = 0
pack_low_cell_id = 0
pack_fault = 0
pack_lv_supply = 0


log_freq = 60
log_time_prev = 0
log_time_current = 0
log_directory = "/home/veloce/logs"




def is_float(value):
    try:
        float(value)  # Attempt to convert to float
        return True
    except ValueError:
        return False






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
# GUI setup
window = sg.Window('Car Dashboard Panel', layout, no_titlebar=True, finalize=True, size=(900, 580), background_color='black')


ser = None
port = "/dev/ttyUSB0"
baudrate = 460800
serial_timeout = 0.010




os.makedirs(log_directory, exist_ok=True)
current_datetime = datetime.now().strftime('%Y-%m-%d_%H-%M-%S')
filename = f'{log_directory}/log_{current_datetime}.csv'
csv_file = open(filename, 'w', newline='', encoding="utf-8")
csv_writer = csv.writer(csv_file)


# headers = [
#     'date', 'time', 'milliseconds', 'motor_rpm', 'motor_temp', 'pack_voltage',
#     'pack_temp', 'pack_current_adc1', 'pack_current_adc2', 'pack_high_cell',
#     'pack_low_cell', 'pack_high_cell_id', 'pack_low_cell_id', 'pack_fault', 'pack_lv_supply'
# ]
# csv_writer.writerow(headers)




def serial_read():
    global motor_rpm, motor_temp, pack_hv, pack_temp, pack_current_adc2, pack_high_cell, pack_low_cell, pack_high_cell_id, pack_low_cell_id, pack_fault, pack_lv_supply
    global log_time_prev, log_time_current, csv_writer, csv_file


    while True:
        serial_data = ser.readline().decode(errors="replace").strip().split(',')
        print(serial_data)
        time.sleep(0.010)


        if len(serial_data) == 12:
            if serial_data[0].isdigit():
                motor_rpm = int(serial_data[0])
                window['motor_rpm'].update(motor_rpm)
                window['motor_rpm_bar'].update(motor_rpm)


            if is_float(serial_data[1]):
                motor_temp = float(serial_data[1])
                window['motor_temp'].update(motor_temp)


            if is_float(serial_data[2]):
                pack_hv = float(serial_data[2])
                window['pack_hv'].update(pack_hv)


            if is_float(serial_data[3]):
                pack_temp = float(serial_data[3])
                window['pack_temp'].update(pack_temp)


            if is_float(serial_data[5]):
                pack_current_adc2 = float(serial_data[5])


            if is_float(serial_data[6]):
                pack_high_cell = float(serial_data[6])
                window['pack_high_cell'].update(pack_high_cell)


            if is_float(serial_data[7]):
                pack_low_cell = float(serial_data[7])
                window['pack_low_cell'].update(pack_low_cell)


            if serial_data[8].isdigit():
                pack_high_cell_id = int(serial_data[8])
                window['pack_high_cell_id'].update(pack_high_cell_id)


            if serial_data[9].isdigit():
                pack_low_cell_id = int(serial_data[9])
                window['pack_low_cell_id'].update(pack_low_cell_id)


            if serial_data[10].isdigit():
                pack_fault = int(serial_data[10])


            if is_float(serial_data[11]):
                pack_lv_supply = float(serial_data[11])
                window['pack_lv_supply'].update(pack_lv_supply)


            now = datetime.now()
            date = now.strftime('%Y-%m-%d')
            time_str = now.strftime('%H:%M:%S')
            milliseconds = f"{now.microsecond // 1000:03d}"
            row = [date, time_str, milliseconds] + serial_data
            log_time_current = time.time()
            if log_time_current - log_time_prev >= 1 / log_freq:
                csv_writer.writerow(row)
                csv_file.flush()  # Flush the data to the operating system
                os.fsync(csv_file.fileno())
                log_time_prev = log_time_current




def update_gui():
    while True:
        window.refresh()




def initialize_serial_connection():
    global ser
    while ser is None:
        try:
            ser = serial.Serial(port, baudrate, timeout=serial_timeout)
        except serial.SerialException as e:
            print(f"Serial Exception: {e}")
            print("Retrying in 1 seconds...")
            time.sleep(1)
    print("Connected to " + port)




# Start the serial connection and threads
initialize_serial_connection()


# Start the serial read thread
serial_thread = threading.Thread(target=serial_read, daemon=True)
serial_thread.start()


# Start the GUI update thread
gui_thread = threading.Thread(target=update_gui, daemon=True)
gui_thread.start()


try:
    while True:
        event, values = window.read(timeout=100)
        if event == sg.WINDOW_CLOSED:
            break


except KeyboardInterrupt:
    print("Exiting program...")


finally:
    window.close()
    if ser:
        ser.close()
    if csv_file:
        csv_file.close()








