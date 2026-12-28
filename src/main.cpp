#include <M5StickCPlus2.h>
#include <Preferences.h>
#include "counter_mode.h"
#include "history_mode.h"
#include "score_mode.h"
#include "settings_mode.h"
#include "keys.h"
#include "profile.h"
#include "ui.h"
#include "update.h"
#include "Arduino.h"

const unsigned long DIM_DURATION_MS = 2000;
const unsigned long POWER_OFF_HOLD_MS = 2000;
const unsigned long RESET_HOLD_MS = 1500;
const unsigned long long AUTO_OFF_TIMEOUT_US = 1800ULL * 1000000ULL;

CounterMode counterMode;
ScoreMode scoreMode;
HistoryMode historyMode;
SettingsMode settingsMode;
Mode *modes[] = {&counterMode, &scoreMode, &historyMode, &settingsMode};
const int MODE_COUNT = sizeof(modes) / sizeof(modes[0]);
int currentModeIndex = 0;

unsigned long lastActivity = 0;
bool isDimmed = false;
unsigned long lastHoldRepeat = 0;

int loadMode();
void saveMode(int mode);
void sleep();
bool checkStartupReset();

void drawScreen()
{
    Frame frame;
    drawHeader(modes[currentModeIndex]->name());
    modes[currentModeIndex]->draw();
    drawBattery(M5.Power.getBatteryLevel(), M5.Power.isCharging() == M5.Power.is_charging);
    drawPages(currentModeIndex, MODE_COUNT);
    drawProfile(currentProfile());
}

void setup()
{
    auto cfg = M5.config();
    M5.begin(cfg);
    setupUi();
    secondaryKey.setHoldThresh(RESET_HOLD_MS);
    modeKey.setHoldThresh(POWER_OFF_HOLD_MS);

    loadProfile();
    currentModeIndex = loadMode();
    settingsMode.setModes(&counterMode, &scoreMode, &historyMode);
    scoreMode.setSettingsMode(&settingsMode);
    counterMode.setSettingsMode(&settingsMode);
    historyMode.setSettingsMode(&settingsMode);
    scoreMode.setHistoryMode(&historyMode);
    counterMode.setHistoryMode(&historyMode);
    primaryKey.setHoldThresh(modes[currentModeIndex]->getHoldThreshold());

    for (int i = 0; i < MODE_COUNT; i++)
    {
        modes[i]->load();
    }

    M5.Lcd.setRotation(0);
    M5.Display.setBrightness(settingsMode.getBrightness());
    drawStatus("Trakarc", firmwareVersion());
    delay(500);

    if (checkStartupReset())
    {
        for (int i = 0; i < MODE_COUNT; i++)
        {
            modes[i]->reset();
        }
    }

    while (digitalRead(GPIO_NUM_35) == LOW)
    {
        delay(10);
    }
    M5.update();

    drawScreen();
    lastActivity = millis();
}

void loop()
{
    unsigned long now = millis();
    M5.update();
    updateKeys(settingsMode.isLeftHanded());

    if (modeKey.isPressed() || primaryKey.isPressed() || secondaryKey.isPressed())
    {
        lastActivity = millis();
        if (isDimmed)
        {
            M5.Display.setBrightness(settingsMode.getBrightness());
            isDimmed = false;
        }
    }

    if (primaryKey.wasClicked())
    {
        if (modes[currentModeIndex]->onPrimaryPress())
        {
            drawScreen();
        }
        lastActivity = millis();
    }

    if (primaryKey.wasHold())
    {
        if (modes[currentModeIndex]->onPrimaryLongPress())
        {
            drawScreen();
        }
    }

    if (primaryKey.isHolding())
    {
        unsigned long holdRepeatInterval = modes[currentModeIndex]->getHoldRepeatIntervalMs();
        if (lastHoldRepeat == 0 || now - lastHoldRepeat >= holdRepeatInterval)
        {
            if (modes[currentModeIndex]->onPrimaryHoldRepeat())
            {
                drawScreen();
            }
            lastHoldRepeat = now;
        }
    }

    if (primaryKey.isReleased())
    {
        lastHoldRepeat = 0;
    }

    if (secondaryKey.wasClicked())
    {
        if (modes[currentModeIndex]->onSecondaryPress())
        {
            drawScreen();
        }
    }

    if (secondaryKey.wasHold())
    {
        if (modes[currentModeIndex]->onSecondaryLongPress())
        {
            drawScreen();
        }
    }

    if (modeKey.wasClicked())
    {
        modes[currentModeIndex]->onExit();
        currentModeIndex = (currentModeIndex + 1) % MODE_COUNT;
        modes[currentModeIndex]->onEnter();
        primaryKey.setHoldThresh(modes[currentModeIndex]->getHoldThreshold());
        saveMode(currentModeIndex);
        drawScreen();
    }

    if (modeKey.wasHold())
    {
        drawStatus("À bientôt", "");
        delay(500);
        M5.Power.powerOff();
    }

    unsigned long inactiveTime = millis() - lastActivity;

    const unsigned long screenTimeout = settingsMode.getScreenTimeoutMs();
    if (inactiveTime >= screenTimeout)
    {
        sleep();
    }
    else if (inactiveTime >= screenTimeout - DIM_DURATION_MS && !isDimmed)
    {
        M5.Display.setBrightness(settingsMode.getDimBrightness());
        isDimmed = true;
    }

    delay(10);
}

int loadMode()
{
    Preferences prefs;
    prefs.begin("app", true);
    int mode = prefs.getInt("mode", 0);
    prefs.end();
    return mode;
}

void saveMode(int mode)
{
    Preferences prefs;
    prefs.begin("app", false);
    prefs.putInt("mode", mode);
    prefs.end();
}

bool checkStartupReset()
{
    if (digitalRead(GPIO_NUM_35) != LOW)
    {
        return false;
    }

    drawStatus("Tout effacer ?", "Maintenir appuyé", COLOR_RED);

    unsigned long start = millis();
    while (millis() - start < 1000)
    {
        if (digitalRead(GPIO_NUM_35) != LOW)
        {
            return false;
        }
        delay(10);
    }

    drawStatus("Effacé", "", COLOR_GREEN);
    delay(300);

    return true;
}

void sleep()
{
    M5.Display.sleep();
    M5.Display.waitDisplay();
    enableKeysWakeup(settingsMode.isLeftHanded());
    esp_sleep_enable_timer_wakeup(AUTO_OFF_TIMEOUT_US);
    esp_light_sleep_start();

    esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
    if (cause == ESP_SLEEP_WAKEUP_TIMER)
    {
        M5.Power.powerOff();
    }

    waitKeysReleased(settingsMode.isLeftHanded());
    M5.Lcd.wakeup();
    M5.Display.setBrightness(settingsMode.getBrightness());
    isDimmed = false;
    M5.update();
    modes[currentModeIndex]->onWakeUp();
    drawScreen();
    lastActivity = millis();
}