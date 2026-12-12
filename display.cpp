#include "display.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
static uint32_t lastUpdate = 0;

static void printLine(uint8_t row, const char* text) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", text);   // remplit avec des espaces
  lcd.setCursor(0, row);
  lcd.print(buf);
}

void display_init() {
  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
  printLine(0, "S.C.C.S.");
  printLine(1, "Demarrage...");
}

void display_update(const SensorData& s, uint32_t now) {
  if (now - lastUpdate < LCD_PERIOD_MS) return;
  lastUpdate = now;

  char l1[24], l2[24];

  // Ligne 1 : temperature de stockage + etat
  if (s.tStorageValid)
    snprintf(l1, sizeof(l1), "T:%.1fC %s", s.tStorage, controller_stateName(controller_state()));
  else
    snprintf(l1, sizeof(l1), "T:--.-C %s", controller_stateName(controller_state()));

  // Ligne 2 : cause d'alarme > avertissement > infos ambiantes
  if (controller_cause() != CAUSE_NONE)
    snprintf(l2, sizeof(l2), "!%s", controller_causeName(controller_cause()));
  else if (controller_lightWarning())
    snprintf(l2, sizeof(l2), "Lumiere allumee!");
  else if (s.doorOpen)
    snprintf(l2, sizeof(l2), "Porte ouv. %lus", (unsigned long)controller_doorOpenSeconds());
  else if (s.dhtValid)
    snprintf(l2, sizeof(l2), "A:%.0fC H:%.0f%% Ferm", s.tAmbient, s.humidity);
  else
    snprintf(l2, sizeof(l2), "Ambiance: N/A");

  printLine(0, l1);
  printLine(1, l2);
}
