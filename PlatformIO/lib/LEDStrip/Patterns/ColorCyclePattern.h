#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class ColorCyclePattern : public PatternBase
{
public:
    ColorCyclePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    ColorCyclePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, String& params);

    void setup();
    void update();

    void paramsChanged(String& params);

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{1};
    void animUpdate(const AnimationParam& param);

    long _duration = 5000;
};