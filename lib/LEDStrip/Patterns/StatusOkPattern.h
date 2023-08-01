#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class StatusOkPattern : public PatternBase
{
public:
    StatusOkPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);

    void setup();
    void update();

    bool isAnimating();

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{2};
    void fadeAnimUpdate(const AnimationParam& param);
    void colorAnimUpdate(const AnimationParam& param);

    RgbwColor _startingPixelColor[255];
    RgbwColor _pixelColor = RgbwColor(0, 255, 0, 0);
};