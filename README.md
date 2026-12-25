# Home Exercise Tracker

An Arduino device that guides physiotherapy patients through their exercises at home and records how each one felt. A Python dashboard then shows clinicians how pain and difficulty change over time.

Built for ECE 198 at the University of Waterloo, in response to CCCARE's remote (at-home) care challenge.


![The device](images/device.jpg)

## How it works

1. The patient follows 8 exercises on the OLED screen and rates pain and difficulty from 0 to 10 with a potentiometer.
2. If pain is 7 or higher, the device tells them to contact the clinic.
3. Each exercise is saved in EEPROM, so the data survives a power loss.
4. An LED blinks when the next workout is due.
5. `extract.py` imports the data over USB serial into `sessions.csv`.
6. `dashboard.py` charts pain and difficulty per workout and per exercise.

```
Arduino (EEPROM)  --USB serial-->  extract.py  -->  sessions.csv  -->  dashboard.py
```

## Design choices

- **No data lost on export:** the device clears its memory only after the computer confirms that the data was saved. If no confirmation arrives within 5 seconds, it keeps everything and asks the user to try again.
- **Compact storage:** each entry takes 5 bytes (session, exercise, amount, difficulty, pain), so 200 entries, or 25 workouts, fit in 1 KB of EEPROM.
- **No network connection:** data goes from the device to one computer over USB, and no patient names are stored.

## Hardware

| Part | Connection |
|---|---|
| Arduino Uno | |
| SSD1306 OLED, 128x64 | I2C (SDA/SCL), address 0x3C |
| Up button | Pin 2 |
| Down button | Pin 3 |
| Confirm button | Pin 4 |
| Reminder LED | Pin 5, with a 220 ohm resistor |
| Potentiometer | A0 |

The buttons connect to ground and use the Arduino's internal pull-up resistors.

## Getting started

**Arduino**

1. In the Arduino IDE, install the **Adafruit SSD1306** and **Adafruit GFX** libraries.
2. Open `exercise_tracker/exercise_tracker.ino` and upload it to the board.

**Dashboard**

1. Install the Python packages:
   ```bash
   pip install streamlit pandas pyserial
   ```
2. In `extract.py`, set `PORT` to your Arduino's serial port.
3. Start the dashboard:
   ```bash
   streamlit run dashboard.py
   ```
4. Click **Import from Arduino**, then choose **Export Data** on the device.

`sessions.csv` contains sample data, not real patient data.

## Limitations

- This is a course prototype, not a medical device.
- The exercise plan is written in the code, so changing it means uploading the sketch again.
- The device has no clock, so the dashboard shows the import date, not the workout date, this is supposed to be solved in a later version with an RTC module and a battery.
- The reminder is set to 1 minute for demonstrations. It is meant to be 24 hours.

## Author

Designed, built and programmed by Alexandre Bombardier.
