#pragma once

#include <M5StickCPlus2.h>

void setClock(const char *httpDate);
uint16_t today();
String formatDay(uint16_t day);
