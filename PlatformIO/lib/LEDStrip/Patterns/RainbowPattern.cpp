#include "RainbowPattern.h"
#include "RdJson.h"

RainbowPattern::RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _patternName = "Rainbow";
}

RainbowPattern::RainbowPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &params) :
    RainbowPattern::RainbowPattern(pStrip)
{
    // Handler parameters
    paramsChanged(params);
}

void RainbowPattern::setup()
{
    animations.StartAnimation(0, _delay, std::bind(&RainbowPattern::rainbowAnimUpdate, this, std::placeholders::_1));
}

void RainbowPattern::update()
{
    animations.UpdateAnimations();
}

void RainbowPattern::paramsChanged(String &params)
{
    long delay = RdJson::getLong("delay", _delay, params.c_str());
    if (delay != _delay)
    {
        _delay = delay;
        animations.ChangeAnimationDuration(0, _delay);
    }
}

bool RainbowPattern::isPaused()
{
    return animations.IsPaused();
}

void RainbowPattern::pause()
{
    animations.Pause();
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