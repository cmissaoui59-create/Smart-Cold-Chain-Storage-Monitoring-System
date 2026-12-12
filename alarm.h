#pragma once
#include <Arduino.h>
#include "controller.h"

void alarm_init();
void alarm_update(SystemState st, bool compressorOn, uint32_t now);
