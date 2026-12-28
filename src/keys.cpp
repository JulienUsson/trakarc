#include "keys.h"

m5::Button_Class primaryKey;
m5::Button_Class secondaryKey;

void setupKeys()
{
    pinMode(KEY_RIGHT_SHARED_PIN, INPUT);
    pinMode(KEY_LEFT_PIN, INPUT_PULLUP);
    pinMode(KEY_RIGHT_PIN, INPUT_PULLUP);
}

void updateKeys(bool primaryOnRight)
{
    const bool left = digitalRead(KEY_LEFT_PIN) == LOW;
    const bool right = digitalRead(KEY_RIGHT_PIN) == LOW;
    const unsigned long now = millis();
    primaryKey.setRawState(now, (primaryOnRight ? right : left) || digitalRead(GPIO_NUM_37) == LOW);
    secondaryKey.setRawState(now, (primaryOnRight ? left : right) || digitalRead(GPIO_NUM_39) == LOW);
}

void enableKeysWakeup()
{
    gpio_wakeup_enable(GPIO_NUM_37, GPIO_INTR_LOW_LEVEL);
    gpio_wakeup_enable(KEY_LEFT_PIN, GPIO_INTR_LOW_LEVEL);
    gpio_wakeup_enable(KEY_RIGHT_PIN, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
}

void waitKeysReleased()
{
    while (digitalRead(GPIO_NUM_37) == LOW || digitalRead(KEY_LEFT_PIN) == LOW || digitalRead(KEY_RIGHT_PIN) == LOW)
    {
        delay(10);
    }
    delay(20);
}
