#include "keys.h"

m5::Button_Class primaryKey;
m5::Button_Class secondaryKey;
m5::Button_Class modeKey;

static gpio_num_t indexPin(bool leftHanded)
{
    return leftHanded ? RIGHT_BUTTON_PIN : LEFT_BUTTON_PIN;
}

static gpio_num_t palmPin(bool leftHanded)
{
    return leftHanded ? LEFT_BUTTON_PIN : RIGHT_BUTTON_PIN;
}

void updateKeys(bool leftHanded)
{
    const unsigned long now = millis();
    primaryKey.setRawState(now, digitalRead(indexPin(leftHanded)) == LOW);
    secondaryKey.setRawState(now, digitalRead(FRONT_BUTTON_PIN) == LOW);
    modeKey.setRawState(now, digitalRead(palmPin(leftHanded)) == LOW);
}

void enableKeysWakeup(bool leftHanded)
{
    gpio_wakeup_disable(palmPin(leftHanded));
    gpio_wakeup_enable(indexPin(leftHanded), GPIO_INTR_LOW_LEVEL);
    gpio_wakeup_enable(FRONT_BUTTON_PIN, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
}

void waitKeysReleased(bool leftHanded)
{
    while (digitalRead(FRONT_BUTTON_PIN) == LOW || digitalRead(indexPin(leftHanded)) == LOW)
    {
        delay(10);
    }
    delay(20);
}
