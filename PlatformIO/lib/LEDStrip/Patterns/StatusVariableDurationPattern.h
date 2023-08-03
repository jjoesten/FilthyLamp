#pragma once

#include "PatternBase.h"
#include <NeoPixelAnimator.h>

class StatusVariableDurationPattern : public PatternBase
{
public:
    StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip);
    StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, String &patternParams);
    StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, RgbwColor pixelColor);
    StatusVariableDurationPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* pStrip, RgbwColor pixelColor, long fadeDownDuration, long constantDuration, long fadeUpDuration);

    void setup();
    void update();

    void paramsChanged(String& params);
    bool isAnimating();

    bool isPaused();
    void pause();

private:
    NeoPixelAnimator animations{4};
    void fadeDownAnimUpdate(const AnimationParam& param);
    void constantAnimUpdate(const AnimationParam& param);
    void fadeUpAnimUpdate(const AnimationParam& param);

    long _fadeDownDuration = 500;
    long _constantDuration = 1000;
    long _fadeUpDuration = 500;

    bool _firstRun = true;

    std::vector<RgbwColor> _initialPixelColor;
    RgbwColor _pixelColor = RgbwColor(255, 0, 0, 0);
};