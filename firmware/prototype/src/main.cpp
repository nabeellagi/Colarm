#include <Arduino.h>

/**

NOTES

AVAILABLE PINS GPIO
8 -> RST TFT
9 -> DC TFT
5 -> BCLK AMPLIFIER / BUZZER TEMPORARY GPIO
6 -> LRC (WS) AMPLIFIER
7 -> DIN AMPLIFIER
3

0
1
2
12 -> SCK TFT
11 -> MOSI TFT
10  --> CS TFT

----

IMPORTANT
1. Temporarily uses buzzer instead of audio amplifier for now

*/

#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
#include <ESP32Time.h>

// SET UP TFT LCD
#define TFT_DC 9
#define TFT_CS 10
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC);

// IMPORT IMAGES
#include "img/tenna_sit.h"

// SET UP AUDIO OUTPUT
#define BUZZER_PIN 5

// SET UP RTC
ESP32Time rtc;
unsigned long lastClockUpdate = 0;

// STYLES
#define BGCOLOR 0xef19
#define PRIMARY 0xc228

// UTILS
void sound(int duration){
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
}

String convertGetDay(int dy){
  switch (dy) {
    case 1:
      return "Mon.";
      break;
    case 2:
      return "Tue.";
      break;
    case 3:
      return "Wed.";
      break;
    case 4:
      return "Thu.";
      break;
    case 5 :
      return "Fri.";
      break;
    case 6 :
      return "Sat.";
      break;
    case 7 :
      return "Sun.";
      break;
    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);
  rtc.setTime(1, 1, 1, 1, 1, 2001);

  // Initialize TFT
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(BGCOLOR);

  // tft.setCursor(20, 120);
  // tft.setTextColor(ILI9341_RED);
  // tft.setTextSize(3);
  // tft.println("Nabeel Adriansyah");
}

void loop() {
  delay(10);

  // Main clock
  unsigned long now = millis();
  if(now - lastClockUpdate >= 1000){
    lastClockUpdate = now;

    tft.fillRect(60, 200, 160, 60, BGCOLOR);

    // TIME
    // Hour and Minute
    tft.setCursor(28, 160);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(4);
    tft.print(rtc.getTime("%H:%M"));
    // Seconds
    tft.setCursor(145, 160);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(2);
    tft.print(rtc.getTime("%S"));

    // DATE
    // Day
    tft.setCursor(27, 125);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(2);
    tft.print(convertGetDay(rtc.getDayofWeek() + 1));

    // Underlined Day
    tft.fillRect(27, 150, 30, 3, PRIMARY);

    // Month and year
    tft.setCursor(255, 10);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(1);
    tft.print(rtc.getTime("%d/%m/%Y"));

    tft.drawRGBBitmap(100, 30, tenna_sit, 110, 110);
  }
  
}