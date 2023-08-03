#include "LampConfigurations.h"

const char *LampConfigurations::_lampConfigs[] = {

    "{"
    " \"lampType\": \"DIYHue Singe Floor Lamp\","
    " \"ledStrip\":"
    " {"
    "   \"ledPin\": \"2\","
    "   \"pixelCount\": \"81\""
    " },"
    " \"button\":"
    " {"
    "   \"buttonPin\": \"15\","
    "   \"ledPin\": \"12\""
    " }"
    "}"
    ,

    "{"
    " \"lampType\": \"DIYHue Singe Table Lamp\","
    " \"ledStrip\":"
    " {"
    "   \"ledPin\": \"2\","
    "   \"pixelCount\": \"40\""
    " },"
    " \"button\":"
    " {"
    "   \"buttonPin\": \"15\","
    "   \"ledPin\": \"12\""
    " }"
    "}"
};

const int LampConfigurations::_numLampConfigs = sizeof(LampConfigurations::_lampConfigs) / sizeof(const char *);