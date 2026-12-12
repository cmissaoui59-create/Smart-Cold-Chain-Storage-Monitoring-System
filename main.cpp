// S.C.C.S. - Smart Cold Chain & Storage Monitoring System
// main.cpp : initialisation, boucle principale, coordination des modules.
#include <Arduino.h>
#include "config.h"
#include "sensors.h"
#include "controller.h"
#include "alarm.h"
#include "display.h"

static uint32_t lastLog = 0;
static SystemState lastState = STATE_NORMAL;

void setup() {
  Serial.begin(115200);
  sensors_init();
  controller_init();
  alarm_init();
  display_init();
  Serial.println("S.C.C.S. demarre");
}

void loop() {
  uint32_t now = millis();

  sensors_update(now);                              // 1) mesurer
  const SensorData& s = sensors_get();
  controller_update(s, now);                        // 2) decider
  alarm_update(controller_state(), controller_compressorOn(), now);  // 3) agir
  display_update(s, now);                           // 4) afficher

  // Journal serie : changement d'etat + rapport periodique
  if (controller_state() != lastState) {
    lastState = controller_state();
    Serial.printf("[ETAT] -> %s %s\n", controller_stateName(lastState),
                  controller_causeName(controller_cause()));
  }
  if (now - lastLog >= LOG_PERIOD_MS) {
    lastLog = now;
    Serial.printf("Tstock=%.2fC Tamb=%.1fC H=%.0f%% Porte=%s LDR=%d Compresseur=%s Etat=%s\n",
                  s.tStorage, s.tAmbient, s.humidity,
                  s.doorOpen ? "OUVERTE" : "FERMEE", s.lightRaw,
                  controller_compressorOn() ? "ON" : "OFF",
                  controller_stateName(controller_state()));
  }
}
