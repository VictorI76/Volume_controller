import serial
from ctypes import cast, POINTER
from comtypes import CLSCTX_ALL
from pycaw.pycaw import AudioUtilities, ISimpleAudioVolume

PORT = 'COM5'
BAUDRATE = 115200

#  Objects
ser = serial.Serial(port=PORT, baudrate=BAUDRATE)
device = AudioUtilities.GetSpeakers()
volume = device.EndpointVolume

print(f"Sart reading from serial port {PORT}")

while True:
    if (ser.in_waiting > 0) :
        value = ser.readline()  
        valueStr = str(value, 'utf-8')
        valueStr = valueStr.strip()

        if valueStr.isnumeric():
            valueInt = int(valueStr)
            soundLevel = float(valueInt) / 100
            volume.SetMasterVolumeLevelScalar(soundLevel, None)


