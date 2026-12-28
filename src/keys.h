#pragma once

#include <M5StickCPlus2.h>

const gpio_num_t FRONT_BUTTON_PIN = GPIO_NUM_37;
const gpio_num_t RIGHT_BUTTON_PIN = GPIO_NUM_39;
const gpio_num_t LEFT_BUTTON_PIN = GPIO_NUM_35;

extern m5::Button_Class primaryKey;
extern m5::Button_Class secondaryKey;
extern m5::Button_Class modeKey;

void updateKeys(bool leftHanded);
void enableKeysWakeup(bool leftHanded);
void waitKeysReleased(bool leftHanded);
