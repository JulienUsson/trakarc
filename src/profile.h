#pragma once

#include <M5StickCPlus2.h>

const unsigned int PROFILE_COUNT = 3;

void loadProfile();
void selectProfile(unsigned int profile);
unsigned int currentProfile();
String profileStorage(const char *name);
