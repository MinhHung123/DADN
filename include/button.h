#ifndef __BUTTON_H__
#define __BUTTON_H__

#include <Arduino.h>
#include "task_coreIot.h"
#define BUTTON_PIN_1 8
#define BUTTON_PIN_2 9

void scanButton();
void updateAndPulish();

#endif