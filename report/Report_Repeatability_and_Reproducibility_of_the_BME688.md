# Repeatability and Reproducibility of the BME688 environmental sensor

# Report

**Authors:** Laura van Uffelt (2504132), Leon Fischer (2504129), Iliane-Antoin Joli (2504126)

**Course Id:** 5051229

**Course Name:** Sensors and Signal Conditioning 

## Introduction and Problem Definition

The aim of this project work is to determine the characteristics of the BME688 environmental sensor. These characteristics include for example repeatability and reproducibility. The BME688 measures pressure, humidity, temperature and gas resistance. The most important value in this project is the resistance and how this reacts to different smells. This project uses tap water and hand sanitizer.

## Measurement Setup

To measure the parameters of the BME688, the sensor is connected to a ESP32S2 via I2C. No further amplification of the sensor signals was needed, since the sensor outputs is through a digital bus I2C

The measurements were conducted on the 12th of November, 2025 in the Embedded Lab (EDU C3027). The long term measurement was conducted over night.

### Data collection

Because the ESP32S2 has no SD card slot, measurement data must be transferred externally for permanent storage. For this purpose, a Raspberry Pi 4B was added to the setup. 

![Fig1: Measuring Setup with Raspberry Pi 4B (left), ESP32-S2 (on breadboard) and BME688 sensor (below)](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/IMG_4196.jpg)

Fig1: Measuring Setup with Raspberry Pi 4B (left), ESP32-S2 (on breadboard) and BME688 sensor (below)

Data exchange between the devices is handled via a simple MQTT connection: the Pi acts as the **MQTT broker**, while the ESP32-S2 operates as the **MQTT client**.

The ESP publishes the BME sensor measurement stream to the topic `bme`. which the Pi subscribes to. A Python script running as a system service on the Pi continuously logs the received data to CSV files on its SD card. Via SSH, these files can then be easily uploaded to the project’s GitLab repository for further analysis.

![Fig2: Flow of measurement data](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/Sensors_Setup.png)

Fig2: Flow of measurement data

The button on **Pin 0** of the ESP32-S2 was integrated to control the logging process:

- **Short press:** Creates a new CSV file named `YYYY-MM-DD_measurement_ID.csv` and begins logging incoming measurements to it, where *ID* is an incrementing counter.
- **Long press:** Stops the active logging process.

In the following, the setup described here will be referred to as the *measuring setup.*

### Development environment

- C++ in VSCode with PlatformIO extension using the following external libraries
    - `Arduino.h`, `Wire.h`
    - `Adafruit_Sensor.h`, `Adafruit_BME680.h`
    - `WiFi.h`, `PubSubClient.h`
- File logging in python using
    - `paho.mqtt.client`, `re`, `csv`, `time`, `datetime`, `pathlib`
- Serial logging in python using
    - `keyboard`, `pyserial`
- Plotting in python jupyter notebooks, using
    - `pandas`, `matplotlib`, `numpi`, `sklearn`

## Test Plan

To test different hand sanitizer concentration we used the following test plan:

1. 200 ml Tap Water
2. 400ml Tap Water + one spray of hand sanitizer (high concentration)
3. 600 ml Tap Water + one spray of hand sanitizer (middle concentration)
4. 800 ml Tap Water + one spray of hand sanitizer (low concentration)

To test the influence of temperature we used the following test plan:

1. 800 ml Tap Water + one spray of hand sanitizer (low concentration) in 22 °C
2. 800 ml Tap Water + one spray of hand sanitizer (low concentration) in 5°C (Fridge)

To test the how the sensor measures the data over a longer period of time, we measured 24h.

We did not test the influence of humidity or pressure, since those parameters are difficult to control.

## Lab Setup

![Fig3: Measuring in lab](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/Untitled-1.jpg)

Fig3: Measuring in lab

The *measurement setup* as described before is placed in a jar containing the solution we wish to measure and sealed. A control environmental sensor is put on top to measure accuracy.

## Linearity

To measure linearity we had different concentrations of hand sanitizer in water. Since the exact concentrations are not know, we simply labeled them as high, middle and low. The amount of hand sanitizer can be estimated at 2ml and this was diluted in different amounts of water (400ml, 600ml, 800ml).

![Fig4: Linearity Test](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik.png)

Fig4: Linearity Test

As seen in the graph, the three measured concentrations approximately follow a linear curve. Since we only measured three concentrations it is difficult to say, if it overall follows a linear curve. For this we would need more measurements and the knowledge of how much hand sanitizer we actually used and what the ratio to water is.

## Repeatability

To report the repeatability of the sensor, we measured in the same environment (Embedded Lab) and with the same sensor (RED). In total around 450 measurements were taken during a time span of 10 minutes. All of this was taken into account. 

![Fig5: Resistance Measurement Uncertainty](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%201.png)

Fig5: Resistance Measurement Uncertainty

The graph shows the distribution of the resistance.

**Uncertainty:**  10.671 kΩ ± 0.837 kΩ (k=2)

The reported accuracy for the sensor is 5% for ethanol (hand sanitizer). Higher than our measured uncertainty of around 7.84% at k=2.

![Fig6: Reported ethanol accuracy. Source: BME688 Datasheet](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image.png)

Fig6: Reported ethanol accuracy. Source: BME688 Datasheet

This is most likely due to testing conditions not being perfect, other chemical compounds can interfere with the sensor and produce a wider range of values.

We conducted a similar experiment with Temperature, with a known temperature (of 8°C)

![Fig6: Temperature over time](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%201.png)

Fig6: Temperature over time

**Uncertainty :** 8.373 °C ± 0,504°C (k = 2)

The reported accuracy is ±0.5, which is almost exactly the same as our measured value.

![image.png](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%202.png)

The true temperature being 8.0°C (measured with a control environmental sensor), the actual Accuracy is likely lower (of around 0,877°C at k = 2). This is likely due to the sensor heating itself up over time, and changing the results. 

### Long term measurement

To determine how the measurement time influences the results, we made a measurement over 24 hours.

![Fig7: Resistance over time](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%202.png)

Fig7: Resistance over time

During the long term measurement it could be observed, that the sensor saturates quite fast. After that the resistance is stable at around 5.68kΩ. This means that the sensor does not give usable data as soon as it saturates. For future experiments this needs to be taken into account.
    

## Reproducibility

To test the reproducibility we measured in different environments. 

### Temperature

For different temperatures we took a measurement in the fridge.

![Fig8: Resistance Distribution ](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%203.png)

Fig8: Resistance Distribution 

**Uncertainty:** 8.427 kΩ ± 0.02828 kΩ (k = 2)

### Different sensors

We also tested the setup with different BME688 sensor:

![Fig9: Resistance Comparison ](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%204.png)

Fig9: Resistance Comparison 

**Uncertainty:** 11.863 kΩ ± 2.720 Ω (k=2)

One of the sensors seems to have an offset. Since we only tested two sensors, it is not possible to say which one is offset.

The reported deviation for sensor-to-sensor is 15%, lower than our calculated value of 19.13%

![Fig10: Reported deviation. Source: BME688 Datasheet](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%203.png)

Fig10: Reported deviation. Source: BME688 Datasheet

The difference can be also explained due to imperfect testing conditions and low amount of sensors tested.

### Humidity

We did not actively change the humidity, but due to the measurement setup some differences in humidity occurred. After analyzing the resistance vs. humidity, it can be said that the higher the humidity the lower the resistance gets. This behavior could be observed in most of our measurements, but not in all.

![Fig11: Resistance vs Humidity](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%205.png)

Fig11: Resistance vs Humidity

### Pressure

We did not actively change the pressure, that is why the values of pressure are really close to each other. After analyzing all measurements it can be said, that pressure seems to not have a big influence.

![Fig12: Resistance vs Pressure](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%206.png)

Fig12: Resistance vs Pressure

## Sensitivity

In the following, we compare the measured sensitivity for temperature, humidity and pressure of the sensor with the datasheet.

### Temperature

![Fig13: Resistance vs Pressure](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%201.png)

Fig13: Resistance vs Pressure

We measured a resolution of 0.01, which is consistent with the sensor output :
2025-11-19 09:37:30, 8.70
2025-11-19 09:37:39, 8.71

This is also consistent with the datasheet. 

![Fig14: Report on resolution. Source: BME688 Datasheet](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%204.png)

Fig14: Report on resolution. Source: BME688 Datasheet

### Humidity

![Fig15: Resistance vs Pressure](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%205.png)

Fig15: Resistance vs Pressure

We measured a resolution of 0.01 % relative humidity, which is not consistent with the datasheet.

![Fig16: Reported resolution. Source: BME688 Datasheet](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%206.png)

Fig16: Reported resolution. Source: BME688 Datasheet

This can be likely explained with rounding the value and the small amount of noise per measurement.

### Pressure

![Fig17: Resistance vs Pressure](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/grafik%206.png)

Fig17: Resistance vs Pressure

The measured resolution is 0.01 Pa, which is consistent with sensor output. and the reported resolution.

![Fig18: Resolution. Source: BME688 Datasheet](Repeatability%20and%20Reproducibility%20of%20the%20BME688%20en/image%207.png)

Fig18: Resolution. Source: BME688 Datasheet

The smallest change it can detect is 0.01 Pa.

## Conclusion

In general the testing results are close to the datasheet declarations. Deviations for accuracy/uncertainty can be explained with not having perfect laboratory conditions.

We were able to get meaningful results for the repeatability of the resistance value by collecting sufficient amount of data in a stable environment.

In order to be able to reliably report the reproducibility, it would need more than two sensors as one sensor seems to be drifting. At least we were able to to test the sensor in different environmental conditions.  

# Link to Codebase

[https://git.dc.turkuamk.fi/laura.vanuffelt/bme_sensor_project](https://git.dc.turkuamk.fi/laura.vanuffelt/bme_sensor_project)

# Sources

1. [**BME688 Datasheet**](https://www.bosch-sensortec.com/products/environmental-sensors/gas-sensors/bme688/)[: bme688-ds000-1.pdf](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bme688-ds000.pdf)