#pragma once
#include <Arduino.h>

struct SensorData {
  float tStorage = NAN;      // temperature de stockage (DS18B20)
  bool  tStorageValid = false;
  float tAmbient = NAN;      // temperature ambiante (DHT22)
  float humidity = NAN;      // humidite ambiante (DHT22)
  bool  dhtValid = false;
  bool  doorOpen = false;    // etat de la porte (anti-rebond)
  int   lightRaw = 0;        // luminosite brute (0-4095)
  bool  lightOn = false;     // lumiere detectee dans la chambre
};

void sensors_init();
void sensors_update(uint32_t now);      // non bloquant
const SensorData& sensors_get();
