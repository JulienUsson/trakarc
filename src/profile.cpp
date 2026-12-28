#include "profile.h"
#include <Preferences.h>

static unsigned int profile = 0;

void loadProfile()
{
    Preferences prefs;
    prefs.begin("app", true);
    profile = prefs.getUInt("profile", 0) % PROFILE_COUNT;
    prefs.end();
}

void selectProfile(unsigned int selected)
{
    profile = selected % PROFILE_COUNT;
    Preferences prefs;
    prefs.begin("app", false);
    prefs.putUInt("profile", profile);
    prefs.end();
}

unsigned int currentProfile()
{
    return profile;
}

String profileStorage(const char *name)
{
    return profile == 0 ? String(name) : String(name) + (profile + 1);
}
