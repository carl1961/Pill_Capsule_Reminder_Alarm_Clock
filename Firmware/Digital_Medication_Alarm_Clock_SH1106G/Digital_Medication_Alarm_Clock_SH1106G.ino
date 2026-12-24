#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>   // For 1.3" OLED. Change to Adafruit_SSD1306.h if needed
#include <EEPROM.h>

RTC_DS3231 rtc;
Adafruit_SH1106G display(128, 64, &Wire, -1);  // or Adafruit_SSD1306

const int BUZZER   = 8;
const int BTN_MODE = 2;
const int BTN_ADJ  = 3;
const int BTN_ACK  = 4;

#define NUM_ALARMS 2

struct Alarm {
  uint8_t hour;
  uint8_t minute;
  bool enabled;
};

Alarm alarms[NUM_ALARMS];
const char* labels[NUM_ALARMS] = {"Morning", "Evening"};
const char* daysOfWeek[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

bool alarmActive = false;
int activeAlarm = -1;
int lastTriggeredDay = -1;

// Setting mode
bool settingMode = false;
int setField = 0;          // 0-5 = alarms, 6-10 = time/date
unsigned long lastButtonTime = 0;

// Temporary values while setting time/date
int setYear, setMonth, setDay, setHour, setMinute;

void loadAlarms() {
  for (int i = 0; i < NUM_ALARMS; i++) {
    int addr = i * 3;
    alarms[i].hour    = EEPROM.read(addr);
    alarms[i].minute  = EEPROM.read(addr + 1);
    alarms[i].enabled = EEPROM.read(addr + 2);
    if (alarms[i].hour > 23) alarms[i].hour = (i == 0) ? 8 : 20;
    if (alarms[i].minute > 59) alarms[i].minute = 0;
  }
}

void saveAlarms() {
  for (int i = 0; i < NUM_ALARMS; i++) {
    int addr = i * 3;
    EEPROM.write(addr,     alarms[i].hour);
    EEPROM.write(addr + 1, alarms[i].minute);
    EEPROM.write(addr + 2, alarms[i].enabled);
  }
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN_MODE, INPUT_PULLUP);
  pinMode(BTN_ADJ,  INPUT_PULLUP);
  pinMode(BTN_ACK,  INPUT_PULLUP);

  Wire.begin();
  if (!rtc.begin()) while (1);

  // Uncomment ONLY the very first time if the RTC has never been set
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // For SH1106 (1.3"):
  if (!display.begin(0x3C)) while (1);   // was display.begin(SSD1306_SWITCHCAPVCC, 0x3C) true for 128×32, false (or omit) for 128×64
  // For SSD1306 (0.96") use instead:
  // if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) while (1);
  
  loadAlarms();
  display.clearDisplay();
  display.display();
}

void loop() {
  DateTime now = rtc.now();
  bool modePressed = (digitalRead(BTN_MODE) == LOW);
  bool adjPressed  = (digitalRead(BTN_ADJ)  == LOW);
  bool ackPressed  = (digitalRead(BTN_ACK)  == LOW);

  // ==================== SETTING MODE ====================
  if (settingMode) {
    // Mode = next field
    if (modePressed && millis() - lastButtonTime > 300) {
      setField++;
      if (setField > 10) {
        // Done — save and exit
        settingMode = false;
        saveAlarms();
        rtc.adjust(DateTime(setYear, setMonth, setDay, setHour, setMinute, 0));
        setField = 0;
      }
      lastButtonTime = millis();
    }

    // Adj = increment current field
    if (adjPressed && millis() - lastButtonTime > 180) {
      if (setField <= 5) {
        // Alarm fields: 0-2 Morning, 3-5 Evening
        int idx   = setField / 3;
        int field = setField % 3;
        if (field == 0) alarms[idx].hour   = (alarms[idx].hour + 1) % 24;
        if (field == 1) alarms[idx].minute = (alarms[idx].minute + 1) % 60;
        if (field == 2) alarms[idx].enabled = !alarms[idx].enabled;
      } else {
        // Time / Date fields
        switch (setField) {
          case 6:  setHour   = (setHour + 1) % 24; break;
          case 7:  setMinute = (setMinute + 1) % 60; break;
          case 8:  setDay    = (setDay % 31) + 1; break;
          case 9:  setMonth  = (setMonth % 12) + 1; break;
          case 10: setYear   = (setYear >= 2099) ? 2024 : setYear + 1; break;
        }
      }
      lastButtonTime = millis();
    }

    // Ack = save & exit early
    if (ackPressed && millis() - lastButtonTime > 300) {
      settingMode = false;
      saveAlarms();
      rtc.adjust(DateTime(setYear, setMonth, setDay, setHour, setMinute, 0));
      lastButtonTime = millis();
    }

    // ----- Setting display -----
    display.clearDisplay();
    display.setTextColor(SH110X_WHITE);  // display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);

    if (setField <= 5) {
      int idx = setField / 3;
      display.print("SET ");
      display.println(labels[idx]);

      display.setTextSize(2);
      display.setCursor(15, 18);
      if (alarms[idx].hour < 10) display.print('0');
      display.print(alarms[idx].hour);
      display.print(':');
      if (alarms[idx].minute < 10) display.print('0');
      display.print(alarms[idx].minute);

      display.setTextSize(1);
      display.setCursor(0, 48);
      display.print(alarms[idx].enabled ? "ON " : "OFF");
      display.print(setField % 3 == 0 ? " HOUR" : setField % 3 == 1 ? " MIN" : " ON/OFF");
    } else {
      display.println("SET TIME & DATE");
      display.setCursor(0, 16);
      display.print("Time: ");
      if (setHour < 10) display.print('0');
      display.print(setHour);
      display.print(':');
      if (setMinute < 10) display.print('0');
      display.print(setMinute);

      display.setCursor(0, 32);
      display.print("Date: ");
      if (setMonth < 10) display.print('0');
      display.print(setMonth);
      display.print('/');
      if (setDay < 10) display.print('0');
      display.print(setDay);
      display.print('/');
      display.print(setYear);

      display.setCursor(0, 50);
      const char* fields[] = {"", "", "", "", "", "", "HOUR", "MIN", "DAY", "MONTH", "YEAR"};
      display.print("Field: ");
      display.print(fields[setField]);
    }
    display.display();
    return;
  }

  // ==================== ENTER SETTING MODE ====================
  static unsigned long pressStart = 0;
  if (modePressed && !alarmActive) {
    if (pressStart == 0) pressStart = millis();
    if (millis() - pressStart > 2000) {
      settingMode = true;
      setField = 0;
      // Capture current RTC time so we can edit it
      setYear   = now.year();
      setMonth  = now.month();
      setDay    = now.day();
      setHour   = now.hour();
      setMinute = now.minute();
      pressStart = 0;
    }
  } else {
    pressStart = 0;
  }

  // ==================== ALARM CHECK ====================
  for (int i = 0; i < NUM_ALARMS; i++) {
    if (alarms[i].enabled &&
        now.hour() == alarms[i].hour &&
        now.minute() == alarms[i].minute &&
        lastTriggeredDay != now.day() &&
        !alarmActive) {
      alarmActive = true;
      activeAlarm = i;
      lastTriggeredDay = now.day();
    }
  }

  // Acknowledge / silence
  if (alarmActive && ackPressed) {
    alarmActive = false;
    noTone(BUZZER);
    delay(250);
  }

  // ==================== NORMAL DISPLAY ====================
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE); // display.setTextColor(SSD1306_WHITE);

  // 12-hour time
  int displayHour = now.hour() % 12;
  if (displayHour == 0) displayHour = 12;
  bool isPM = now.hour() >= 12;

  display.setTextSize(2);
  display.setCursor(8, 0);
  if (displayHour < 10) display.print('0');
  display.print(displayHour);
  display.print(':');
  if (now.minute() < 10) display.print('0');
  display.print(now.minute());

  display.setTextSize(1);
  display.setCursor(100, 4);
  display.print(isPM ? "PM" : "AM");

  // Date
  display.setCursor(0, 24);
  display.print(daysOfWeek[now.dayOfTheWeek()]);
  display.print(" ");
  if (now.month() < 10) display.print('0');
  display.print(now.month());
  display.print('/');
  if (now.day() < 10) display.print('0');
  display.print(now.day());

  // Bottom line
  display.setCursor(0, 46);
  if (alarmActive) {
    display.print("TAKE ");
    display.print(labels[activeAlarm]);
    display.println("MEDICINE!");
    tone(BUZZER, 800);
  } else {
    display.print("Next: ");
bool found = false;
int bestMinutes = 24 * 60 + 1;   // larger than any possible
int bestIndex = -1;

int nowMinutes = now.hour() * 60 + now.minute();

for (int i = 0; i < NUM_ALARMS; i++) {
  if (!alarms[i].enabled) continue;
  int alarmMinutes = alarms[i].hour * 60 + alarms[i].minute;
  int diff = alarmMinutes - nowMinutes;
  if (diff <= 0) diff += 24 * 60;   // next day
  if (diff < bestMinutes) {
    bestMinutes = diff;
    bestIndex = i;
  }
}

if (bestIndex >= 0) {
  int h = alarms[bestIndex].hour % 12;
  if (h == 0) h = 12;
  if (h < 10) display.print('0');
  display.print(h);
  display.print(':');
  if (alarms[bestIndex].minute < 10) display.print('0');
  display.print(alarms[bestIndex].minute);
  display.print(alarms[bestIndex].hour >= 12 ? "PM" : "AM");
  found = true;
}
if (!found) display.print("None");
    noTone(BUZZER);
  }

  display.display();
  delay(80);
}