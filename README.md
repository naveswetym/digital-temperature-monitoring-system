🌡️ Digital Temperature Monitoring System

An Arduino-based temperature monitoring system using a DS18B20 digital sensor. Displays live temperature readings on a 16x2 LCD and indicates temperature zones using a 3-colour LED system with a buzzer alert for critical temperatures.


Simulated using Wokwi




📌 Problem Statement

Unmonitored temperature in industrial, storage, or server environments can cause equipment damage or safety hazards. This system provides continuous automated monitoring with instant visual and audio alerts across multiple temperature zones.


⚙️ How It Works


DS18B20 sensor reads temperature every second via the OneWire protocol
Temperature is displayed live on the 16x2 I2C LCD
A 3-colour LED indicates the current zone instantly at a glance
At critical temperature (>50°C) → red LED blinks + buzzer sounds



🌈 Temperature Zones

RangeStatusIndicatorBelow 0°CVERY COLDGreen LED blinks0°C – 15°CCOOLGreen LED ON15°C – 35°CWARMYellow LED ON35°C – 50°CHOTRed LED ONAbove 50°CHOT ALERT!Red LED blinks + Buzzer


🔧 Components Used

ComponentPurposeArduino UNOMain microcontrollerDS18B20 Temperature SensorPrecise digital temperature reading16x2 I2C LCD DisplayLive temperature displayGreen LEDCold / Cool indicatorYellow LEDWarm / Normal indicatorRed LEDHot / Danger indicatorBuzzerCritical temperature audio alert


🗺️ Pin Configuration

PinComponent2DS18B20 Data (OneWire)6Green LED7Yellow LED8Red LED9BuzzerSDA/SCLI2C LCD (0x27)


💻 Simulation

Built and tested on Wokwi online simulator.


📚 Libraries Required

Install via Arduino Library Manager:


OneWire — by Paul Stoffregen
DallasTemperature — by Miles Burton
LiquidCrystal_I2C — by Frank de Brabander
Wire.h — built into Arduino IDE



👤 Author

Naveswety M

B.E. – Electronics and Communication Engineering

Sathyabama Institute of Science and Technology, Chennai
