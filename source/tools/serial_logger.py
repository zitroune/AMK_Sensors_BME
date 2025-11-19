import serial
import threading
import sys
from datetime import datetime
import time
import keyboard

import os
import platform

#Should be platform indpendant, also would need generic solution for building
if platform.system() == "Windows":
    PORT = "COM11"
else:
    PORT = "/dev/ttyUSB0"

ser = serial.Serial(PORT,115200) #will need to find the right com port, ANNOYINNNNGGGGGGGG AAAA
outfile = open('data.csv', 'w')

def read_serial():
    while True:
        timestart = datetime.now()
        line = ser.readline().decode(errors='ignore').strip()
        timend = datetime.now()
        timing = timend - timestart
        difference = round(timing.total_seconds(), 2)

        outfile.write(f"{line},{difference}\n")
        outfile.flush()
        

def put_annotation():
    while True:
        keyboard.wait('a')
        print("Enter annotation: ")
        label = input()
        timestamp = datetime.now()
        outfile.write(f"{timestamp},{label}\n")
        outfile.flush()
        print(f"{timestamp},{label}")

threading.Thread(target=read_serial, daemon=True).start()
#put_annotation()

ser.close()

