import serial
import threading
import sys
from datetime import datetime
import time
import keyboard

ser = serial.Serial("COM9",115200) #will need to find the right com port, ANNOYINNNNGGGGGGGG AAAA
outfile = open('data.csv', 'a')

def read_serial():
    while True:
        line = ser.readline().decode(errors='ignore').strip()
        outfile.write(f"{line}\n")
        outfile.flush()
        print(f"{line}")

def put_annotation():
    while True:
        keyboard.wait('a')
        label = input("Enter annotation: ")
        timestamp = datetime.now()
        outfile.write(f"{timestamp},{label}\n")
        outfile.flush()
        print(f"{timestamp},{label}")

threading.Thread(target=read_serial, daemon=True).start()
put_annotation()