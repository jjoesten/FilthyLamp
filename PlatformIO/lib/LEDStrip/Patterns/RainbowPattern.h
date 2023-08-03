#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class RainbowPattern : public PatternBase
{
public:
    RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, String& params);

    void setup();
    void update();

    void paramsChanged(String &params);

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{1};
    void rainbowAnimUpdate(const AnimationParam& param);
    
    long _delay = 500;
    uint16_t _frontPixel;
};