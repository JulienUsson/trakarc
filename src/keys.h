#pragma once

#include <M5StickCPlus2.h>

const gpio_num_t KEY_USB_SIDE_PIN = GPIO_NUM_26;
const gpio_num_t KEY_CORD_SIDE_PIN = GPIO_NUM_25;
const gpio_num_t KEY_CORD_SIDE_SHARED_PIN = GPIO_NUM_36;

extern m5::Button_Class primaryKey;
extern m5::Button_Class secondaryKey;

void setupKeys();
void updateKeys(bool leftHanded);
void enableKeysWakeup();
void waitKeysReleased();
