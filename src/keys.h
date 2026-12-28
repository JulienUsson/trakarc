#pragma once

#include <M5StickCPlus2.h>

const gpio_num_t KEY_LEFT_PIN = GPIO_NUM_26;
const gpio_num_t KEY_RIGHT_PIN = GPIO_NUM_25;
const gpio_num_t KEY_RIGHT_SHARED_PIN = GPIO_NUM_36;

extern m5::Button_Class primaryKey;
extern m5::Button_Class secondaryKey;

void setupKeys();
void updateKeys(bool primaryOnRight);
void enableKeysWakeup();
void waitKeysReleased();
