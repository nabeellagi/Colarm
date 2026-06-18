<div align="center">
<h1> Colarm </h1>
<p>The Alarm That Won't Shut Up Until You Beat Its Game
</p>
<img src="zine/zine.png" width="400">
</div>

----

## What is Colarm
Colarm, which stands for "colored alarm," is an ESP32-based alarm device, paired with a simple HTML web game. By utilizing ILI9341 for display and MAX98357A for audio amplifiers, Colarm brings you a customizable alarm that you can configure based on your preference!

Add images and texts, set your own wakey-wakey time, and do anything else!

This device is heavily inspired by an app called NeuroNation, which has lots of brain game activity. So I was thinking, what if there's a device to warm up our brains? Basically, it wouldn't stop ringing until you beat the game.

Design-wise, as you can see, it is inspired by Tenna from the game Deltarune. Having a TV-head-like design, I think he would make a great reference for the device's style. 

----

## How to Use it
### Coding & Flashing

This is the main loop. Open up Arduino IDE, write your firmware, and flash it to the console over USB-C.

1. Install [Arduino IDE](https://www.arduino.cc/en/software) and add ESP32 board support.
2. Plug the console into your PC via USB-C.
3. Open the firmware that the repo provided. You might want to modify it according to your own configuration. The firmware was originally made using Wokwi and Platform IO!
4. Select the correct board: ESP32-S3 XIAO SEED.
5. Hit upload, watch it flash, and iterate. :D

### How To DIY

Here are some tips to configure your own Colorm!

First of all, set the correct time here:

```
rtc.setTime(55, 59, 11, 1, 1, 2001);
```

Or you can add your own library that detects the time automatically, or you can also extend the firmware to create an interface to adjust the date easily!



Add your own WiFi!

```WiFi.begin(ssid, password); ```



And also configure your own wakey-wakey time!

```
int alarmHour = 12;
int alarmMinute = 0;
```



In order to get the IP address, watch the serial monitor. Additionally, you can plug the Colarm you've flashed into a power source in order to use it without a laptop!

The lack of web interface to change the time of the alarm is intentional! So you won't be able to change the alarm time when you're feeling lazy on a random morning and get back to sleep. Unless you just woke up, flash everything and go back to sleep.

### Can I use Wokwi and Platform IO?

You are also able to prototype the firmware using Wokwi and Platform IO.
NOTE: WHEN USING A PHYSICAL DEVICE, YOU MIGHT WANT TO UTILIZE THE LITTLEFS AND MAX98357A LIBRARIES TO PLAY THE SOUND! CUSTOMIZE IT! ADD YOUR OWN MUSIC!

---

## Hardware Overview

| Name | Functionality |
|------|----------------|
| ESP32-S3 (XIAO Seed Studio) | Main microcontroller running the firmware |
| MAX98357A | I2S digital audio amplifier |
| ILI9341 | TFT LCD display driver |
| ACEIRMC Mini Speaker 3W 8Ohm | Speaker output |

---

## Assembly
<p align="center">
  <img src="casing/render/side.png" alt="Console assembly side view" width="480"/>
  <br/>
  <img src="casing/render/magnet.png" alt="Console assembly side zoom" width="480"/>
  <br/>
  <img src="casing/render/back.png" alt="Colarm Back Part" width="480"/>
</p>

How to assemble
1. 3D print your enclosure, and then superglue eight 6×3 mm neodymium magnets into your enclosure's slot. With a strong attached magnet in the enclosure, this ensures a safe, flexible case that makes it easier to prototype.
2. Screw the PCBs using M3x12 screws for each board in their places.
3. Connect all JST connections and finally... Attach the enclosure together! 

[Open Colarm CAD Assembly](https://cad.onshape.com/documents/ff33e8dad363aeed07157f86/w/45096e52963f1541d51de53a/e/d18c708619cc9c2441b36287?renderMode=0&uiState=6a3418057250bbd0267574ea)

### PCB Overview

<p align="center">
  <img src="hardware/screenshots/esp1.png" alt="PCBs" width="480"/>
  <br/>
  <img src="hardware/screenshots/esp2.png" alt="PCBs" width="480"/>
  <br/>
  <img src="hardware/screenshots/esp3.png" alt="PCBs" width="480"/>
  <br/>
  <img src="hardware/screenshots/ili1.png" alt="PCBs" width="480"/>
  <br/>
  <img src="hardware/screenshots/ili2.png" alt="PCBs" width="480"/>
</p>

---