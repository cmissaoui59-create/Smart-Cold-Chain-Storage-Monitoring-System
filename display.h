#pragma once
#include <Arduino.h>
#include "sensors.h"
#include "controller.h"

void display_init();
void display_update(const SensorData& s, uint32_t now);
