#include "PatternBase.h"

PatternBase::PatternBase(NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method> *pStrip) :
    _pStrip(pStrip)
{
    _pixelCount = _pStrip->PixelCount();
}

PatternBase::~PatternBase()
{
    if (_pStrip)
        delete _pStrip;
}

void PatternBase::paramsChanged(String &params)
{
}

String PatternBase::getName()
{
    return _patternName;
}

bool PatternBase::isAnimating()
{
    return false;
}

void PatternBase::pause()
{
}

bool PatternBase::isPaused()
{
    return false;
}
