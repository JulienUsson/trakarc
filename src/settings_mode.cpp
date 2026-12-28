#include "settings_mode.h"
#include "counter_mode.h"
#include "history_mode.h"
#include "profile.h"
#include "score_mode.h"
#include "ui.h"
#include "update.h"

constexpr uint8_t SettingsMode::DISTANCES[];

const char *SettingsMode::getTargetTypeLabel(TargetType type)
{
    switch (type)
    {
    case TARGET_CLASSIQUE:
        return "Classique";
    case TARGET_TRISPOT:
        return "Trispot";
    case TARGET_FIELD:
        return "Campagne";
    case TARGET_HIT_OR_MISS:
        return "Tout ou rien";
    default:
        return "Inconnu";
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
    case TARGET_HIT_OR_MISS:
        return 1;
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
    case TARGET_HIT_OR_MISS:
        return score ? COLOR_GREEN : COLOR_RED;
    case TARGET_FIELD:
        if (score >= 5)
            return COLOR_ACCENT;
        else if (score >= 1)
            return COLOR_DARK_RING;
        else
            return COLOR_SURFACE;
    default:
        if (score >= 9)
            return COLOR_ACCENT;
        else if (score >= 7)
            return COLOR_RED;
        else if (score >= 5)
            return COLOR_BLUE;
        else if (score >= 3)
            return COLOR_DARK_RING;
        else if (score >= 1)
            return COLOR_TEXT;
        else
            return COLOR_SURFACE;
    }
}

void SettingsMode::setModes(CounterMode *counter, ScoreMode *score, HistoryMode *history)
{
    counterMode = counter;
    scoreMode = score;
    historyMode = history;
}

void SettingsMode::load()
{
    Preferences prefs;
    prefs.begin("settings", true);
    brightnessLevel = prefs.getUInt("bright", 2);
    screenTimeoutLevel = prefs.getUInt("screenOff", 0);
    leftHanded = prefs.getBool("leftHand", false);
    prefs.end();

    prefs.begin(profileStorage("settings").c_str(), true);
    targetType = (TargetType)prefs.getUInt("target", TARGET_CLASSIQUE);
    sessionLevel = prefs.getUInt("session", 0);
    distanceLevel = prefs.getUInt("distance", 0);
    endSize = prefs.getUInt("endSize", 6);
    prefs.end();
}

void SettingsMode::save()
{
    Preferences prefs;
    prefs.begin("settings", false);
    prefs.putUInt("bright", brightnessLevel);
    prefs.putUInt("screenOff", screenTimeoutLevel);
    prefs.putBool("leftHand", leftHanded);
    prefs.end();

    prefs.begin(profileStorage("settings").c_str(), false);
    prefs.putUInt("target", targetType);
    prefs.putUInt("session", sessionLevel);
    prefs.putUInt("distance", distanceLevel);
    prefs.putUInt("endSize", endSize);
    prefs.end();
}

void SettingsMode::drawMenuItem(MenuItem item, const char *label, const String &value)
{
    if ((item < DEVICE_ITEMS) != (currentItem < DEVICE_ITEMS))
    {
        return;
    }
    const bool selected = currentItem == item;
    const int y = itemY(item);
    gfx().fillSmoothRoundRect(5, y, SCREEN_WIDTH - 10, 28, 8, selected ? COLOR_ACCENT : COLOR_SURFACE);
    drawText(label, 12, y + 14, Font::Small, selected ? COLOR_BACKGROUND : COLOR_MUTED, middle_left);
    drawText(value, SCREEN_WIDTH - 12, y + 14, Font::Small, selected ? COLOR_BACKGROUND : COLOR_TEXT, middle_right);
}

void SettingsMode::draw()
{
    drawMenuItem(PROFILE_ITEM, "Profil", String(currentProfile() + 1));
    drawMenuItem(END_SIZE_ITEM, "Volée", String(endSize));
    const unsigned int ends = getSessionEnds();
    drawMenuItem(SESSION_ITEM, "Séance", ends ? String(ends) + " x " + String(endSize) : String("Libre"));
    drawMenuItem(TARGET_TYPE_ITEM, "", getTargetTypeLabel(targetType));
    if (currentItem < DEVICE_ITEMS)
    {
        drawTarget(24, itemY(TARGET_TYPE_ITEM) + 14, 10);
    }
    const unsigned int distance = getDistance();
    drawMenuItem(DISTANCE_ITEM, "Distance", distance ? String(distance) + " m" : String("Aucune"));
    drawMenuItem(BRIGHTNESS_ITEM, "Luminosité", String(brightnessLevel + 1));
    drawMenuItem(SCREEN_TIMEOUT_ITEM, "Écran", String(getScreenTimeoutMs() / 1000) + " s");
    drawMenuItem(HAND_ITEM, "Main", leftHanded ? "Gauche" : "Droite");
    drawMenuItem(UPDATE_ITEM, "MàJ", firmwareVersion());
    drawMenuItem(RESET_ALL, resetDone ? "Remis à zéro" : "Remise à zéro", "");
    drawText(currentItem < DEVICE_ITEMS ? "1/2" : "2/2", SCREEN_WIDTH - 8, 233, Font::Small, COLOR_MUTED, middle_right);
}

bool SettingsMode::onPrimaryPress()
{
    switch (currentItem)
    {
    case PROFILE_ITEM:
        selectProfile(currentProfile() + 1);
        load();
        counterMode->load();
        scoreMode->load();
        historyMode->load();
        return true;
    case TARGET_TYPE_ITEM:
        scoreMode->reset();
        targetType = (TargetType)((targetType + 1) % TARGET_TYPE_COUNT);
        save();
        return true;
    case END_SIZE_ITEM:
        endSize++;
        if (endSize > 12)
            endSize = 2;
        save();
        return true;
    case SESSION_ITEM:
        sessionLevel = (sessionLevel + 1) % 6;
        save();
        return true;
    case DISTANCE_ITEM:
        scoreMode->reset();
        distanceLevel = (distanceLevel + 1) % sizeof(DISTANCES);
        save();
        return true;
    case BRIGHTNESS_ITEM:
        brightnessLevel = (brightnessLevel + 1) % 3;
        M5.Display.setBrightness(getBrightness());
        save();
        return true;
    case SCREEN_TIMEOUT_ITEM:
        screenTimeoutLevel = (screenTimeoutLevel + 1) % 4;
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
        resetDone = true;
        return true;
    default:
        return false;
    }
}

bool SettingsMode::onPrimaryHoldRepeat()
{
    return (currentItem == DISTANCE_ITEM || currentItem == END_SIZE_ITEM) && onPrimaryPress();
}

void SettingsMode::onEnter()
{
    currentItem = PROFILE_ITEM;
    resetDone = false;
}

void SettingsMode::onWakeUp()
{
}

bool SettingsMode::onSecondaryPress()
{
    currentItem = (MenuItem)((currentItem + 1) % MENU_ITEM_COUNT);
    resetDone = false;
    return true;
}

bool SettingsMode::onSecondaryLongPress()
{
    currentItem = currentItem < DEVICE_ITEMS ? BRIGHTNESS_ITEM : PROFILE_ITEM;
    resetDone = false;
    return true;
}

unsigned int SettingsMode::getSessionEnds() const
{
    const unsigned int levels[] = {0, 6, 10, 12, 20, 24};
    return levels[sessionLevel];
}

unsigned int SettingsMode::getDistance() const
{
    return DISTANCES[distanceLevel];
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

unsigned long SettingsMode::getScreenTimeoutMs() const
{
    const unsigned long levels[] = {5000, 15000, 30000, 60000};
    return levels[screenTimeoutLevel];
}
