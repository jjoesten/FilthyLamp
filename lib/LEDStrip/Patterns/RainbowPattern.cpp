#include "RainbowPattern.h"
#include "ArduinoLog.h"

RainbowPattern::RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
}

void RainbowPattern::setup()
{
    animations.StartAnimation(0, 100, std::bind(&RainbowPattern::rainbowAnimUpdate, this, std::placeholders::_1));
    Log.trace("RainbowPattern StartAnimation\n");
}

void RainbowPattern::update()
{
    animations.UpdateAnimations();
}

void RainbowPattern::rainbowAnimUpdate(const AnimationParam &param)
{
    if (param.state == AnimationState_Completed)
    {
        animations.RestartAnimation(param.index);

        _frontPixel = (_frontPixel + 1) % _pixelCount;

        for (int i = 0; i < _pixelCount; i++)
        {
            float hue = (float)i / (float)_pixelCount;
            HsbColor pixelColor(hue, 1, 1);
            uint16_t pixelIndex = (_frontPixel + i) % _pixelCount;
            
            _pStrip->SetPixelColor(pixelIndex, pixelColor);
        }
    }
}