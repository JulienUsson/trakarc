#pragma once

#include <M5StickCPlus2.h>

const int SCREEN_WIDTH = 135;
const int SCREEN_HEIGHT = 240;

void drawCentered(const String &text, int y, const lgfx::IFont *font, float maxSize, uint16_t color);
void drawMessage(const char *text, uint16_t color);
void drawHeader(const char *name, const char *key);
void drawBattery(int level, bool charging);
