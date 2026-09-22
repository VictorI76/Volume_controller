import serial
import serial.tools.list_ports
import re
import sys
from ctypes import cast, POINTER
from comtypes import CLSCTX_ALL
from pycaw.pycaw import AudioUtilities, ISimpleAudioVolume
import keyboard as kb


comPorts = serial.tools.list_ports.comports()

for port, description, hwid in sorted(comPorts):
    print(f"Port name: {port}\n Description: {description}\n Hwid: {hwid}\n")

port = input("Select a port (Default = COM5):")
if re.search("COM[0-9]", port) == None:
    port = 'COM5'

baudrateStr = input("Select a baudrate (Default = 9600):")
if baudrateStr.isnumeric():
    baudrate = int(baudrateStr)
else:
    baudrate = 9600

#  Objects
ser = serial.Serial(port=port, baudrate=baudrate)
device = AudioUtilities.GetSpeakers()
volume = device.EndpointVolume

print(f"Sart reading from serial port {port}")

while True:
    if (ser.in_waiting > 0) :
        value = ser.readline()  
        valueStr = str(value, 'utf-8')
        valueStr = valueStr.strip()

        if valueStr.isnumeric():

            print(valueStr)

            if valueStr == "201":
                kb.press_and_release("play/pause")
            else:
                valueInt = int(valueStr)
                soundLevel = float(valueInt) / 100
                volume.SetMasterVolumeLevelScalar(soundLevel, None)


