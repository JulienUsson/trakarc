#include "settings_mode.h"
#include "counter_mode.h"
#include "score_mode.h"
#include "ui.h"
#include "update.h"

const char *SettingsMode::getTargetTypeLabel(TargetType type)
{
    switch (type)
    {
    case TARGET_CLASSIQUE:
        return "classique";
    case TARGET_TRISPOT:
        return "trispot";
    case TARGET_FIELD:
        return "campagne";
    default:
        return "inconnu";
    }
}

const char *SettingsMode::getTargetTypeLabel() const
{
    return SettingsMode::getTargetTypeLabel(targetType);
}

unsigned int SettingsMode::getMaxScore() const
{
    switch (targetType)
    {
    case TARGET_CLASSIQUE:
    case TARGET_TRISPOT:
        return 10;
    case TARGET_FIELD:
        return 6;
    default:
        return 10;
    }
}

unsigned int SettingsMode::getMinScore() const
{
    switch (targetType)
    {
    case TARGET_CLASSIQUE:
    case TARGET_FIELD:
        return 1;
    case TARGET_TRISPOT:
        return 6;
    default:
        return 1;
    }
}

uint16_t SettingsMode::getArrowColor(unsigned int score) const
{
    switch (targetType)
    {
    case TARGET_FIELD:
        if (score >= 5)
            return YELLOW;
        else if (score >= 1)
            return DARKGREY;
        else
            return LIGHTGREY;
    default:
        if (score >= 9)
            return YELLOW;
        else if (score >= 7)
            return RED;
        else if (score >= 5)
            return BLUE;
        else if (score >= 3)
            return DARKGREY;
        else if (score >= 1)
            return WHITE;
        else
            return LIGHTGREY;
    }
}

void SettingsMode::setModes(CounterMode *counter, ScoreMode *score)
{
    counterMode = counter;
    scoreMode = score;
}

void SettingsMode::load()
{
    Preferences prefs;
    prefs.begin("settings", true);
    targetType = (TargetType)prefs.getUInt("target", TARGET_CLASSIQUE);
    endSize = prefs.getUInt("endSize", 6);
    brightnessLevel = prefs.getUInt("bright", 2);
    leftHanded = prefs.getBool("leftHand", false);
    prefs.end();
}

void SettingsMode::save()
{
    Preferences prefs;
    prefs.begin("settings", false);
    prefs.putUInt("target", targetType);
    prefs.putUInt("endSize", endSize);
    prefs.putUInt("bright", brightnessLevel);
    prefs.putBool("leftHand", leftHanded);
    prefs.end();
}

void SettingsMode::drawMenuItem(int y, MenuItem item, const char *label, const String &value)
{
    const uint16_t color = currentItem == item ? YELLOW : WHITE;
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(color);
    if (currentItem == item)
    {
        M5.Lcd.fillRect(0, y, 3, 34, YELLOW);
    }
    M5.Lcd.setFont(&fonts::Font2);
    M5.Lcd.drawString(label, 8, value.length() ? y : y + 9);
    M5.Lcd.setFont(&fonts::FreeSansBold9pt7b);
    M5.Lcd.drawString(value.c_str(), 8, y + 17);
}

void SettingsMode::draw()
{
    drawMenuItem(24, RESET_ALL, "Reinitialiser", "");
    drawMenuItem(59, TARGET_TYPE_ITEM, "Blason", getTargetTypeLabel(targetType));
    drawMenuItem(94, END_SIZE_ITEM, "Volee", String(endSize));
    drawMenuItem(129, BRIGHTNESS_ITEM, "Luminosite", String(brightnessLevel + 1));
    drawMenuItem(164, HAND_ITEM, "Main", leftHanded ? "gauche" : "droite");
    drawMenuItem(199, UPDATE_ITEM, "Mise a jour", firmwareVersion());
}

bool SettingsMode::onPrimaryPress()
{
    switch (currentItem)
    {
    case TARGET_TYPE_ITEM:
        targetType = (TargetType)((targetType + 1) % TARGET_TYPE_COUNT);
        scoreMode->reset();
        save();
        return true;
    case END_SIZE_ITEM:
        endSize++;
        if (endSize > 12)
            endSize = 2;
        save();
        return true;
    case BRIGHTNESS_ITEM:
        brightnessLevel = (brightnessLevel + 1) % 3;
        M5.Display.setBrightness(getBrightness());
        save();
        return true;
    case HAND_ITEM:
        leftHanded = !leftHanded;
        save();
        return true;
    case UPDATE_ITEM:
        runUpdate();
        return true;
    case RESET_ALL:
        counterMode->reset();
        scoreMode->reset();
        return false;
    default:
        return false;
    }
}

void SettingsMode::onEnter()
{
    currentItem = RESET_ALL;
}

void SettingsMode::onWakeUp()
{
}

bool SettingsMode::onSecondaryPress()
{
    currentItem = (MenuItem)((currentItem + 1) % MENU_ITEM_COUNT);
    return true;
}

uint8_t SettingsMode::getBrightness() const
{
    const uint8_t levels[] = {80, 160, 255};
    return levels[brightnessLevel];
}

uint8_t SettingsMode::getDimBrightness() const
{
    const uint8_t levels[] = {1, 30, 60};
    return levels[brightnessLevel];
}