#pragma once

// ================================================================
// LED type – uncomment exactly ONE
// ================================================================
#define LED_NEOPIXEL          // WS2812B / WS2811 addressable LED
// #define LED_RGB_CATHODE    // Common-cathode RGB LED (3 PWM pins)
// #define LED_RGB_ANODE      // Common-anode RGB LED  (3 PWM pins, inverted)

#define NEO_COUNT          8   // WS2812B-8 bar
#define BUTTON_DEBOUNCE_MS 50

// ================================================================
// Pins – werden automatisch passend zum gewaehlten Board gesetzt
// (Arduino IDE: Werkzeuge -> Board)
// ================================================================
#if defined(ARDUINO_XIAO_ESP32C6)
// ----------------------------------------------------------------
// Seeed Studio XIAO ESP32-C6  (Board "XIAO_ESP32C6")
// ----------------------------------------------------------------
  #define NEO_PIN     D2    // LED-Datenleitung (GPIO2), ueber 300-Ohm-Widerstand
  #define BUTTON_PIN  D3    // Taster nach GND (GPIO21)
  #define LED_R_PIN   D8    // nur fuer einfache RGB-LED (LED_RGB_*)
  #define LED_G_PIN   D9
  #define LED_B_PIN   D10

  // Akkuanzeige: Spannungsteiler 2x 220 kOhm von BAT+ (nach dem Schalter) nach GND,
  // Mitte an D0. Optional 100 nF von D0 nach GND (ruhigere Messung).
  #define BATTERY_MONITOR  1
  #define BAT_ADC_PIN      D0     // GPIO0 (ADC)
  #define BAT_DIVIDER      2.0f   // (R_oben + R_unten) / R_unten
  #define BAT_CAL          1.00f  // Feinabgleich: Multimeter-Wert / angezeigter Wert

  // Lademodus: Spannungsteiler 68 kOhm (vom 5V-Pin) / 100 kOhm (nach GND), Mitte an D1.
  // Erkennt USB-C UND Ladestation (beide liefern Strom an den 5V-Pin).
  #define CHARGE_MODE      1
  #define PWR_DETECT_PIN   D1     // GPIO1 (kann die Node aus dem Tiefschlaf wecken)

  // Antenne: 0 = Antenne auf der Platine, 1 = externe Antenne am U.FL-Stecker
  #define XIAO_EXT_ANTENNA 0

#else
// ----------------------------------------------------------------
// ESP32 NodeMCU, 30 Pins  (Board "ESP32 Dev Module")
// ----------------------------------------------------------------
  #define NEO_PIN    13   // labeled D13 on board
  #define LED_R_PIN  25
  #define LED_G_PIN  26
  #define LED_B_PIN  27
  #define BUTTON_PIN 18   // labeled D18 on board (active LOW, internal pull-up)

  // Akkuanzeige / Lademodus: beim NodeMCU standardmaessig aus.
  // Zum Einschalten: Spannungsteiler wie beim XIAO, ADC-Pin z.B. 34 (Akku) und 35 (5V-Erkennung).
  #define BATTERY_MONITOR  0
  #define BAT_ADC_PIN      34
  #define BAT_DIVIDER      2.0f
  #define BAT_CAL          1.00f
  #define CHARGE_MODE      0
  #define PWR_DETECT_PIN   35
#endif

// ----------------------------------------------------------------
// Akku (1S-LiPo 3,7 V) – Schwellen in Millivolt
// ----------------------------------------------------------------
#define BAT_LOW_MV       3500   // darunter: "Akku fast leer" (Warnung im Web-UI)
#define BAT_CUTOFF_MV    3300   // darunter (20 s lang, ohne Ladegeraet): Node schaltet sich ab
#define BAT_FULL_MV      4150   // ab hier gilt der Akku beim Laden als voll (Schaetzwert)

// Lademodus: alle so viele Sekunden kurz den Ladestand zeigen (sonst LEDs aus)
#define CHARGE_SHOW_EVERY_S  10
#define CHARGE_BRIGHTNESS    25   // Helligkeit der Ladeanzeige (0..255, Spiel: 80)

// ----------------------------------------------------------------
// Master-WLAN – MUSS zum Master passen (master/config.h)!
// Gespielt wird per ESP-NOW; das WLAN dient nur dazu, den Funkkanal
// des Masters zu finden, und fuer Firmware-Updates vom Master.
// ----------------------------------------------------------------
#define WIFI_SSID          "ESP-CTF-Game"
#define WIFI_PASS          ""
#define MASTER_IP          "192.168.4.1"   // Download-Adresse fuer Updates (nicht aendern)

// (Registrierung, Status alle 2 s und Suchzeiten sind fest im Sketch –
//  sie gehoeren zum Protokoll mit dem Master.)

// ----------------------------------------------------------------
// Stabilitaet
// ----------------------------------------------------------------
#define USE_WATCHDOG   1      // 1 = Node startet neu, falls die Firmware haengt
#define WDT_TIMEOUT_S  30     // Watchdog-Zeit in Sekunden
