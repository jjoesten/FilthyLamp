#include "FirePattern.h"
#include "RdJson.h"

FirePattern::FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _heat.resize(_pixelCount);
    _patternName = "Fire";
}

FirePattern::FirePattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &params) :
    FirePattern::FirePattern(pStrip)
{
    // Handle parameters
    paramsChanged(params);
}

void FirePattern::setup()
{
    animations.StartAnimation(0, _delay, std::bind(&FirePattern::fireAnimUpdate, this, std::placeholders::_1));
}

void FirePattern::update()
{
    animations.UpdateAnimations();
}

void FirePattern::paramsChanged(String &params)
{
    // Check delay
    uint8_t delay = RdJson::getLong("delay", _delay, params.c_str());
    if (delay != _delay)
    {
        _delay = delay;
        animations.ChangeAnimationDuration(0, _delay);
    }

    // Check sparking
    uint8_t sparking = RdJson::getLong("sparking", _sparking, params.c_str());
    if (sparking != _sparking)
    {
        _sparking = sparking;
    }

    // Check cooling
    uint8_t cooling = RdJson::getLong("cooling", _cooling, params.c_str());
    if (cooling != _cooling)
    {
        _cooling = cooling;
    }
}

bool FirePattern::isPaused()
{
    return animations.IsPaused();
}

void FirePattern::pause()
{
    animations.Pause();
}

void FirePattern::fireAnimUpdate(const AnimationParam &param)
{
    if (param.state == AnimationState_Completed)
    {
        animations.RestartAnimation(param.index);

        // Cool all pixels down
        for (int i = 0; i < _pixelCount; i++)
        {
            uint8_t cooldown = random(0, ((_cooling * 10) / _pixelCount) + 2);
            if (cooldown > _heat[i])
                _heat[i] = 0;
            else
                _heat[i] = _heat[i] - cooldown;
        }

        // Diffuse heat
        for (int k = _pixelCount - 1; k >= 2; k--)
        {
            _heat[k] = (_heat[k-1] + _heat[k-2] + _heat[k-2]) / 3;
        }

        // Ignite new sparks
        if (random(100) < _sparking)
        {
            uint8_t y = random(7);
            _heat[y] = _heat[y] + random(160, 255);
        }

        // Convert heat to pixel color and apply to strip
        for (int i = 0; i < _pixelCount; i++)
            setPixelHeatColor(i, _heat[i]);
    }
}

void FirePattern::setPixelHeatColor(int pixel, byte temp)
{
    byte t192 = round((temp/255.0)*191);
    byte heatramp = t192 & 0x3F;
    heatramp <<= 2;

    RgbwColor pixelColor;
    if (t192 > 0x80)
        pixelColor = RgbwColor(255, 255, heatramp, 0);
    else if (t192 > 0x40)
        pixelColor = RgbwColor(255, heatramp, 0, 0);
    else
        pixelColor = RgbwColor(heatramp, 0, 0, 0);

    _pStrip->SetPixelColor(pixel, pixelColor);
}