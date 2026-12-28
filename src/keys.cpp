#include "keys.h"

m5::Button_Class primaryKey;
m5::Button_Class secondaryKey;

void setupKeys()
{
    pinMode(KEY_HAT_SIDE_SHARED_PIN, INPUT);
    pinMode(KEY_USB_SIDE_PIN, INPUT_PULLUP);
    pinMode(KEY_HAT_SIDE_PIN, INPUT_PULLUP);
}

void updateKeys(bool leftHanded)
{
    const bool usbSide = digitalRead(KEY_USB_SIDE_PIN) == LOW;
    const bool hatSide = digitalRead(KEY_HAT_SIDE_PIN) == LOW;
    const unsigned long now = millis();
    primaryKey.setRawState(now, (leftHanded ? hatSide : usbSide) || digitalRead(GPIO_NUM_37) == LOW);
    secondaryKey.setRawState(now, (leftHanded ? usbSide : hatSide) || digitalRead(GPIO_NUM_39) == LOW);
}

void enableKeysWakeup()
{
    gpio_wakeup_enable(GPIO_NUM_37, GPIO_INTR_LOW_LEVEL);
    gpio_wakeup_enable(KEY_USB_SIDE_PIN, GPIO_INTR_LOW_LEVEL);
    gpio_wakeup_enable(KEY_HAT_SIDE_PIN, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
}

void waitKeysReleased()
{
    while (digitalRead(GPIO_NUM_37) == LOW || digitalRead(KEY_USB_SIDE_PIN) == LOW || digitalRead(KEY_HAT_SIDE_PIN) == LOW)
    {
        delay(10);
    }
    delay(20);
}
