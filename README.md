# Alcohol Monitoring Smart Vehicle

A prototype vehicle safety system on Arduino Nano that detects alcohol in the
driver's breath, monitors drowsiness, detects tilt/accidents, and sends SMS
alerts.

## Features
- **Alcohol detection (MQ3):** motor speed scales down as the reading rises;
  above 300 the motor stops and the alert triggers
- **Drowsiness detection:** alert if eyes stay closed for more than 2 seconds
- **Tilt/accident detection (MPU6050):** alert if |AcX| or |AcY| > 8000
- **RPM monitoring (IR sensor):** alert if RPM > 900
- **SMS alerts (SIM800L)** to two contacts, with a 20 second cooldown
- **16x2 I2C LCD** showing alcohol value, RPM and status
- Buzzer and LED indicators

## Hardware
Arduino Nano, MQ3, IR eye sensor, IR speed sensor, MPU6050, NEO-6M GPS,
SIM800L GSM, L293D motor driver, 16x2 I2C LCD (0x27), buzzer, LEDs,
7805 regulator, DC motor

## Pin Connections
| Component | Arduino Pin |
|---|---|
| Motor Enable (EN1) | D5 (PWM) |
| Motor IN1 / IN2 | D13 / D3 |
| LED1 / LED2 | D6 / D7 |
| Buzzer | D8 |
| Eye sensor | D9 |
| Alcohol sensor | A0 |
| IR speed sensor | D2 (interrupt) |
| GPS RX / TX | D11 / D12 |
| GSM RX / TX | D4 / D10 |
| LCD SDA / SCL | A4 / A5 |
| MPU6050 | I2C (A4 / A5) |

## Libraries Required
Install in Arduino IDE (Sketch → Include Library → Manage Libraries):
- `LiquidCrystal I2C`

(`Wire` and `SoftwareSerial` come with the Arduino IDE.)

## How to Use
1. Open `smart_vehicle/smart_vehicle.ino` in Arduino IDE
2. Replace the placeholder phone numbers in `numbers[]`
3. Select board **Arduino Nano**, choose the correct port, and upload

## Known Limitations
- `getGPS()` returns fixed coordinates; live NMEA parsing is not implemented
- MQ3 needs warm-up and calibration; thresholds (100 / 300) were set experimentally
- Prototype only, a DC motor stands in for a real vehicle

## Project Images

### Hardware Model
![Hardware model](images/model_image.jpeg)

### Block Diagram
![Block diagram](images/block_diagram.jpeg)

### Flowchart
![Flowchart](images/flowchart.jpeg)

### SMS Alerts
![SMS alerts](images/alert_images.jpeg)

## Documentation
Full project report: [docs/REPORT_4TH.pdf](docs/REPORT_4TH.pdf)

## Team
Saurabh Singh, Satyendra Yadav, Shikhar Srivastava, Tarun Sharma
Guide: Mrs. Geeta Saini, G. L. Bajaj Institute of Technology and Management
(B.Tech ECE, 2025-26)

