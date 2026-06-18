#include <Arduino.h>

/**

NOTES

----

IMPORTANT
1. Temporarily uses buzzer instead of audio amplifier for now

*/

#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
#include <ESP32Time.h>
#include <WiFi.h>
#include <WebServer.h>
#include "LittleFS.h"
#include "data/game.h"

// Wokwi doesn't have MAX98357A module but I'd like to show the pins here
#define BCLK_MAX 39
#define DIN_MAX 38
#define WS_MAX 40

// SET UP TFT LCD
#define TFT_DC 1
#define TFT_CS 2
#define TFT_RST 4
#define TFT_BL 3

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// IMPORT IMAGES
#include "img/tenna_sit.h"
#include "img/tenna_wave.h"
#include "img/tenna_sleep.h"

// SET UP AUDIO OUTPUT
#define BUZZER_PIN 5

// SET UP RTC
ESP32Time rtc;
WebServer server(80);

// STYLES
#define BGCOLOR 0xef19
#define PRIMARY 0xc228

// GLOBAL VARIABLES FOR CLOCK
unsigned long lastClockUpdate = 0;
int lastHour = -1;

// ALARM CONFIGURATION, CHANGE ACCORDING TO WHAT YOU WANTED!
int alarmHour = 12;
int alarmMinute = 0;
bool isAlarmActive = true;
bool isRinging = false;
bool alreadyTriggeredToday = false;

// WIFI CONFIGURATION
const char* ssid = "Ap?";
const char* password = "kejukeju299";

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
  return "?";
}

void updateTennaSprite(int hour){
  /*
    Sit -> Morning
    Wave -> Noon
    Sleep -> Night
  */

  // Clear area
  tft.fillRect(100, 30, 110, 110, BGCOLOR);

  // Conditional Sprite for Tenna!
  if(hour >= 6 && hour < 12){
    tft.drawRGBBitmap(100, 30, tenna_sit, 110, 110);

    tft.setCursor(120, 140);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(1);
    tft.print("Morning!!");

  }else if(hour >= 12 && hour < 18){
    tft.drawRGBBitmap(100, 30, tenna_wave, 110, 110);

    tft.setCursor(120, 140);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(1);
    tft.print("Afternoon!!");
  }else{
    tft.drawRGBBitmap(100, 30, tenna_sleep, 110, 110);

    tft.setCursor(120, 140);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(1);
    tft.print("Evening!!");
  }
};

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);

  // Initialize LittleFS USE THIS ON PHYSICAL DEVICE! PLATFORM IO HAS TROUBLE WITH LITTLEFS ON WOKWI!
  // if(!LittleFS.begin(true)){
  //   Serial.println("An error has occurred while mounting LittleFS");
  //   return;
  // }
  // Serial.println("LittleFS mounted successfully");

  // WIFI SET UP FOR PHYSICAL DEVICE
  // WiFi.begin(ssid, password);

  WiFi.begin("Wokwi-GUEST", ""); 

  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n Connected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // WEB SERVER SET UP
  // server.on("/", [](){
  //   File file = LittleFS.open("/game.html", "r");
  //   if(!file){
  //     server.send(404, "text/plain", "Game file is missing");
  //     return;
  //   }
  //   server.streamFile(file, "text/html");
  //   file.close();
  // });


  // server.on("/stop_alarm", HTTP_GET, [](){
  //   Serial.println("Alarm stopped via web request!");
  //   sound(100); // Example: sound buzzer for 100ms when alarm is stopped
  //   server.send(200, "text/plain", "Alarm stopped");
  // });

  server.on("/", HTTP_GET, [](){
    server.send_P(200, "text/html", GAME_HTML); 
  });

  server.on("/stop_alarm", HTTP_GET, [](){
    Serial.println("Alarm stopped via web request!");
    isRinging = false;
    alreadyTriggeredToday = true;
    sound(100); // Example: sound buzzer for 100ms when alarm is stopped
    server.send(200, "text/plain", "Alarm stopped");
  });

  server.begin();

  // CHANGE TIME HERE!
  rtc.setTime(55, 59, 11, 1, 1, 2001);

  // Initialize TFT
  SPI.begin(7, -1, 9, -1);
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(BGCOLOR);

}

void loop() {
  server.handleClient();
  delay(10);

  // Main clock
  unsigned long now = millis();
  if(now - lastClockUpdate >= 1000){
    lastClockUpdate = now;

    tft.fillRect(60, 200, 180, 60, BGCOLOR);

    // TIME
    // Hour and Minute
    tft.setCursor(28, 185);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(4);
    tft.print(rtc.getTime("%H:%M"));
    // Seconds
    tft.setCursor(147, 185);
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

    // Change Sprite
    int currentHour = rtc.getHour(true);
    if(currentHour != lastHour){
      lastHour = currentHour;
      updateTennaSprite(lastHour);
    }

    // Alarm logic, add your audio logic here!
    int currentMinute = rtc.getMinute();
    if(currentMinute != alarmMinute || currentHour != alarmHour){
      alreadyTriggeredToday = false;
    }
    if(isAlarmActive && !isRinging && !alreadyTriggeredToday
    && currentHour == alarmHour && currentMinute == alarmMinute){
      isRinging = true;
      // alreadyTriggeredToday = true;
      Serial.println("Alarm ringing!");
      sound(500); // Example: sound buzzer for 500ms when alarm is ringing
    }
    tft.fillRect(140, 165, 320, 21, BGCOLOR);
    tft.setCursor(140, 165);
    tft.setTextColor(PRIMARY, BGCOLOR);
    tft.setTextSize(1);

    if(isRinging){
      tft.print("Alarm ringing! Ring ring!!");
      // sound(500); // Example: sound buzzer for 500ms when alarm is ringing
    }else if(isAlarmActive){
      int totalMinsLeft = (alarmHour * 60 + alarmMinute) - (currentHour * 60 + currentMinute);
      if (totalMinsLeft <= 0) totalMinsLeft += 24 * 60;
      tft.print(String(totalMinsLeft / 60) + "h " + String(totalMinsLeft % 60) + "m left for wakey wakey!");
    }
  }
}
