#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class StatusIndeterminatePattern : public PatternBase
{
public:
    StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, RgbwColor pixelColor);
    StatusIndeterminatePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, RgbwColor pixelColor, long duration);

    void setup();
    void update();

    bool isAnimating();
    void paramsChanged(String &params);

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{2};
    void fadeAnimUpdate(const AnimationParam& param);
    void colorAnimUpdate(const AnimationParam& param);

    long _duration = 2000;

    // RgbwColor _startingPixelColor[255];
    std::vector<RgbwColor> _startingPixelColor;
    RgbwColor _pixelColor = RgbwColor(0, 255, 0, 0);
};