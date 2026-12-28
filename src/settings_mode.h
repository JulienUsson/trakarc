#pragma once

#include "mode.h"

class CounterMode;
class HistoryMode;
class ScoreMode;

class SettingsMode : public Mode
{
public:
    enum TargetType
    {
        TARGET_CLASSIQUE = 0,
        TARGET_TRISPOT,
        TARGET_FIELD,
        TARGET_HIT_OR_MISS,
        TARGET_TYPE_COUNT
    };

    void setModes(CounterMode *counter, ScoreMode *score, HistoryMode *history);
    void draw() override;
    void load() override;
    void save() override;
    bool onPrimaryPress() override;
    bool onPrimaryHoldRepeat() override;
    bool onSecondaryPress() override;
    bool onSecondaryLongPress() override;
    void onEnter() override;
    void onWakeUp() override;
    const char *name() const override { return currentItem < DEVICE_ITEMS ? "Profil" : "Paramètres"; }
    TargetType getTargetType() const { return targetType; }
    bool isHitOrMiss() const { return targetType == TARGET_HIT_OR_MISS; }
    const char *getTargetTypeLabel() const;
    static const char *getTargetTypeLabel(TargetType type);
    unsigned int getMaxScore() const;
    unsigned int getMinScore() const;
    uint16_t getArrowColor(unsigned int score) const;
    unsigned int getSessionEnds() const;
    unsigned int getDistance() const;
    unsigned int getEndSize() const { return endSize; }
    bool isLeftHanded() const { return leftHanded; }
    uint8_t getBrightness() const;
    uint8_t getDimBrightness() const;
    unsigned long getScreenTimeoutMs() const;

private:
    enum MenuItem
    {
        PROFILE_ITEM = 0,
        END_SIZE_ITEM,
        SESSION_ITEM,
        TARGET_TYPE_ITEM,
        DISTANCE_ITEM,
        RESET_ALL,
        DEVICE_ITEMS,
        BRIGHTNESS_ITEM = DEVICE_ITEMS,
        SCREEN_TIMEOUT_ITEM,
        HAND_ITEM,
        UPDATE_ITEM,
        MENU_ITEM_COUNT
    };

    static constexpr uint8_t DISTANCES[] = {0, 10, 15, 18, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70};

    MenuItem currentItem = PROFILE_ITEM;
    TargetType targetType = TARGET_CLASSIQUE;
    unsigned int endSize = 6;
    unsigned int sessionLevel = 0;
    unsigned int distanceLevel = 0;
    unsigned int brightnessLevel = 2;
    unsigned int screenTimeoutLevel = 0;
    bool leftHanded = false;
    bool resetDone = false;
    CounterMode *counterMode = nullptr;
    ScoreMode *scoreMode = nullptr;
    HistoryMode *historyMode = nullptr;

    static int itemY(MenuItem item) { return 28 + item % DEVICE_ITEMS * 32; }
    void drawMenuItem(MenuItem item, const char *label, const String &value);
};
