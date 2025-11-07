# MQTT LOGGER
_mqtt_logger_v02.py_

Python script to subscribe to MQTT logging by the ESP32.
Needs mosquitto, install (depending on system):

Install raspb
	sudo apt install mosquitto mosquitto-clients -y

Activate  
	sudo systemctl enable mosquitto  
	sudo systemctl start mosquitto  
	sudo systemctl status mosquitto

Topic
    bme

Payload
    "START"         - Start of a new measurement, will create a new .csv file
    "CALIBRATION"   - Indicate a calibration phase.

## Test
You can test if your pc receives messages published by the MQTT client on the ESP, for example
    mosquitto_sub -h 172.27.34.165 -p 1884 -t "bme" -v

## MQTT LOGGER SERVICE
install_logger.sh, uses _mqtt_logger_v02

On Raspberry Pi
    cd PROJECTSOURCE/src/tools
    chmod +x install_logger.sh
    ./install_logger.sh

username pi
pw pi

