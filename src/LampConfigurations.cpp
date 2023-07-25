#include "LampConfigurations.h"

const char *LampConfigurations::_lampConfigs[] = {

    "{"
    " \"lampType\": \"DIYHue Singe Floor Lamp\","
    " \"ledStrip\":"
    " {"
    "   \"ledPin\": \"2\","
    "   \"pixelCount\": \"50\""
    " }"
    "}"
    ,

    "{"
    " \"lampType\": \"DIYHue Singe Table Lamp\","
    " \"ledStrip\":"
    " {"
    "   \"ledPin\": \"2\","
    "   \"pixelCount\": \"20\""
    " }"
    "}"
};

const int LampConfigurations::_numLampConfigs = sizeof(LampConfigurations::_lampConfigs) / sizeof(const char *);