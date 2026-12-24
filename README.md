# Pill_Capsule_Reminder_Alarm_Clock
Morning and Evening medicine reminder Alarm

# Pill Capsule Medicine Reminder Alarm Clock

A simple, reliable Arduino-based medication reminder built inside a 3D-printed pill-capsule case.  
Designed to help remember morning and evening medicine with a clear OLED display, loud buzzer, and easy button controls.

<img width="921" height="517" alt="image" src="https://github.com/user-attachments/assets/5be42f7c-880b-4290-b970-093d152f88b4" />



<img width="1280" height="720" alt="image" src="https://github.com/user-attachments/assets/06ff7479-683d-48f6-ae11-924e35142503" />


## Features
- Real-time clock with battery backup (DS3231)
- 1.3″ OLED display (SH1106) showing time (12-hour), date, and next alarm
- Two daily alarms (Morning & Evening)
- Set alarms, time, and date directly with buttons (no computer needed after initial upload)
- Loud 5 V buzzer (SFM-27)
- Settings saved in EEPROM
- Compact pill-capsule 3D-printed enclosure

## Hardware
- Arduino Nano
- DS3231 RTC module (with CR2032 battery)
- 1.3″ I²C OLED (SH1106, 128×64)
- SFM-27 active buzzer
- 3× push buttons (Mode, Adjust, Acknowledge)
- 3D-printed case (PETG recommended)

## Wiring
| Component     | Arduino Pin |
|---------------|-------------|
| OLED SDA      | A4          |
| OLED SCL      | A5          |
| DS3231 SDA    | A4          |
| DS3231 SCL    | A5          |
| Buzzer +      | D8          |
| Buzzer −      | GND         |
| Mode button   | D2          |
| Adjust button | D3          |
| Ack button    | D4          |
| All button commons | GND   |

Power: 5 V via USB (buzzer is loud enough at 5 V).

## Libraries
Install via Arduino Library Manager:
- RTClib (Adafruit)
- Adafruit GFX
- Adafruit SH110X (for the 1.3″ OLED)

## How to Operate

### Normal Display
- Large time with AM/PM
- Day and date
- Next upcoming alarm

### Silence an Alarm
When the buzzer sounds, press the **green Acknowledge** button.  
The alarm stops and will not repeat until the next day.

### Enter Settings
Hold the **yellow Mode** button for about 2 seconds.

### While in Settings
- **Yellow Mode** = next field
- **Blue Adjust** = increase value
- **Green Ack** = save and exit

**Setting order:**
1. Morning hour
2. Morning minute
3. Morning ON/OFF
4. Evening hour
5. Evening minute
6. Evening ON/OFF
7. Current hour
8. Current minute
9. Day
10. Month
11. Year

After the last field (or when you press Ack), everything is saved and the clock returns to normal.

## 3D Printed Case
- Designed as a pill capsule
- Two halves joined with M3 self-tapping screws + alignment lip
- Nano mounted with M2 screws
- Files: `Case_Front.stl`, `Case_Back.stl` 

## First-Time Setup
1. Upload the sketch.
2. Hold Mode to enter settings and set the correct time & date.
3. Set your Morning and Evening alarm times.
4. Press Ack to save.

## License
Open source – feel free to build, modify, and share.

## Credits
Built to help remember daily heart medication.  
Thanks to everyone who shares open-source hardware and code.
Grok           https://grok.com/share/bGVnYWN5LWNvcHk_21277de5-8d27-4656-ae9a-4a7508b8eaca

#######################################################################################################

<img width="596" height="542" alt="image" src="https://github.com/user-attachments/assets/542ddfe0-c5ae-47eb-bda7-6b8e437aa5bf" />

12mm PBS-11A PBS-11B Push Button Switch example: shop around https://www.ebay.com/itm/168453698516
