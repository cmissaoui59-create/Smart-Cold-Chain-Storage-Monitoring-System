#include "sensors.h"
#include "config.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <DHT.h>

static OneWire oneWire(PIN_DS18B20);
static DallasTemperature ds18b20(&oneWire);
static DHT dht(PIN_DHT, DHT22);

static SensorData data;
static uint32_t lastDsRequest = 0, lastDht = 0, lastDoorChange = 0;
static bool dsWaiting = false;
static bool doorRaw = false;

void sensors_init() {
  pinMode(PIN_DOOR, INPUT_PULLUP);
  pinMode(PIN_LDR, INPUT);
  ds18b20.begin();
  ds18b20.setWaitForConversion(false);   // pas d'attente bloquante
  dht.begin();
  doorRaw = (digitalRead(PIN_DOOR) == DOOR_OPEN_LEVEL);
  data.doorOpen = doorRaw;
}

void sensors_update(uint32_t now) {
  // --- DS18B20 : demande puis lecture 800 ms plus tard (sans delay) ---
  if (!dsWaiting && now - lastDsRequest >= DS18B20_PERIOD_MS) {
    ds18b20.requestTemperatures();
    lastDsRequest = now;
    dsWaiting = true;
  } else if (dsWaiting && now - lastDsRequest >= DS18B20_CONV_MS) {
    float t = ds18b20.getTempCByIndex(0);
    dsWaiting = false;
    // -127 = capteur deconnecte ; on rejette aussi les valeurs hors plage
    bool ok = (t != DEVICE_DISCONNECTED_C) && (t > -55.0f) && (t < 125.0f);
    data.tStorageValid = ok;
    if (ok) data.tStorage = t;
  }

  // --- DHT22 : toutes les 2 s ---
  if (now - lastDht >= DHT_PERIOD_MS) {
    lastDht = now;
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    data.dhtValid = !(isnan(h) || isnan(t));
    if (data.dhtValid) { data.humidity = h; data.tAmbient = t; }
  }

  // --- Porte avec anti-rebond non bloquant ---
  bool raw = (digitalRead(PIN_DOOR) == DOOR_OPEN_LEVEL);
  if (raw != doorRaw) { doorRaw = raw; lastDoorChange = now; }
  if (now - lastDoorChange >= DOOR_DEBOUNCE_MS) data.doorOpen = doorRaw;

  // --- Luminosite ---
  data.lightRaw = analogRead(PIN_LDR);
  data.lightOn = (data.lightRaw > LIGHT_THRESHOLD);
}

const SensorData& sensors_get() { return data; }
