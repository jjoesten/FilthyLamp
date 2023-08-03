#include "MeteorRain.h"
#include "RdJson.h"

MeteorRainPattern::MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    PatternBase(pStrip)
{
    _patternName = "MeteorRain";
}

MeteorRainPattern::MeteorRainPattern(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip, String &params) :
    MeteorRainPattern::MeteorRainPattern(pStrip)
{
    // Handle parameters
    paramsChanged(params);
}

void MeteorRainPattern::setup()
{
    animations.StartAnimation(0, _meteorSpeed, std::bind(&MeteorRainPattern::meteorAnimUpdate, this, std::placeholders::_1));
    animations.StartAnimation(1, _fade, std::bind(&MeteorRainPattern::fadeAnimUpdate, this, std::placeholders::_1));
}

void MeteorRainPattern::update()
{
    animations.UpdateAnimations();
}

void MeteorRainPattern::paramsChanged(String &params)
{
    long meteorSpeed = RdJson::getLong("meteorSpeed", _meteorSpeed, params.c_str());
    if (meteorSpeed != _meteorSpeed)
    {
        _meteorSpeed = meteorSpeed;
        animations.ChangeAnimationDuration(0, _meteorSpeed);
    }

    long fade = RdJson::getLong("fade", _fade, params.c_str());
    if (fade != _fade)
    {
        _fade = fade;
        animations.ChangeAnimationDuration(1, _fade);
    }

    int meteorSize = RdJson::getLong("meteorSize", _meteorSize, params.c_str());
    if (meteorSize != _meteorSize)
    {
        _meteorSize = meteorSize;
    }

    bool randomDecay = RdJson::getLong("randomDecay", _randomDecay, params.c_str()) != 0;
    if (randomDecay != _randomDecay)
    {
        _randomDecay = randomDecay;;
    }

    int trailDecay = RdJson::getLong("trailDecay", _trailDecay, params.c_str());
    if (trailDecay != _trailDecay)
    {
        _trailDecay = trailDecay;
    }

    String colorStr = RdJson::getString("color", _colorStr.c_str(), params.c_str());
    if (colorStr != _colorStr)
    {
        _colorStr = colorStr;
        _pixelColor = HtmlColor(strtoul(_colorStr.c_str(), 0, 16));
    }
}

bool MeteorRainPattern::isPaused()
{
    return animations.IsPaused();
}

void MeteorRainPattern::pause()
{
    animations.Pause();
}

void MeteorRainPattern::meteorAnimUpdate(const AnimationParam &param)
{
    float progress = meteorEase(param.progress);
    int nextPixel = progress * _pixelCount;
    for (int j = 0; j < _meteorSize; j++)
    {
        if ((nextPixel-j < _pixelCount) && (nextPixel-j >= 0))
        {
            _pStrip->SetPixelColor(nextPixel-j, _pixelColor);
        }
    }

    if (param.state == AnimationState_Completed)
        animations.RestartAnimation(param.index);
}

void MeteorRainPattern::fadeAnimUpdate(const AnimationParam &param)
{
    if (param.state == AnimationState_Completed)
    {
        animations.RestartAnimation(param.index);

        for (int i = 0; i < _pixelCount; i++)
        {
            if ((!_randomDecay) || (random(10) > 5))
            {
                RgbwColor color = _pStrip->GetPixelColor(i);
                color.Darken(_trailDecay);
                _pStrip->SetPixelColor(i, color);
            }
        }
    }
}
