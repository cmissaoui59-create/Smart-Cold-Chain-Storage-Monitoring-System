#pragma once
// ===== Configuration centrale : broches et parametres du scenario =====
#include <Arduino.h>

// ---- Broches ----
#define PIN_DS18B20   4    // temperature de stockage (OneWire)
#define PIN_DHT       15   // temperature/humidite ambiantes
#define PIN_DOOR      27   // porte (interrupteur)
#define PIN_LDR       34   // luminosite (entree analogique ADC1)
#define PIN_COMPRESSOR 26  // LED bleue = compresseur simule
#define PIN_LED_OK    25   // LED verte
#define PIN_LED_ALARM 33   // LED rouge
#define PIN_BUZZER    32   // buzzer
#define PIN_SDA       21   // LCD I2C
#define PIN_SCL       22   // LCD I2C
#define LCD_ADDR      0x27

// ---- Porte ----
// Interrupteur relie a GND avec INPUT_PULLUP : niveau LOW = contact ferme.
// Si le sens est inverse dans Wokwi, changez cette valeur (LOW <-> HIGH).
#define DOOR_OPEN_LEVEL   LOW
#define DOOR_DEBOUNCE_MS  50UL

// ---- Seuils (valeurs du scenario, pas des limites universelles) ----
#define TEMP_ALARM_ON    8.0f   // alarme temperature critique
#define TEMP_ALARM_OFF   7.0f   // fin d'alarme (hysteresis)
#define TEMP_COOL_ON     6.0f   // demarrage du refroidissement
#define TEMP_COOL_OFF    4.0f   // arret du refroidissement
#define DOOR_TIMEOUT_MS  30000UL // porte ouverte trop longtemps
#define LIGHT_THRESHOLD  2000    // au-dessus = lumiere detectee (a calibrer)

// ---- Periodes (ms) ----
#define DS18B20_PERIOD_MS 1000UL
#define DS18B20_CONV_MS   800UL
#define DHT_PERIOD_MS     2000UL
#define LCD_PERIOD_MS     500UL
#define LOG_PERIOD_MS     2000UL
