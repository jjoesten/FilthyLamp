#pragma once

#include "ConfigBase.h"
#include "ConfigPinMap.h"
#include <NeoPixelBusLg.h>

class PatternBase;

class LEDStrip
{
public:
    LEDStrip(ConfigBase &ledNvValues);
    
    void setup(ConfigBase *pConfig, const char* ledStripName);
    void service();

    void updateLedFromConfig(const uint8_t *pData, int len);
    void updateLedFromConfig(const char* pLedJson);

    void setCode(int code);

    void setLedOnOff(bool ledOn);
    bool getLedOnOff();

private:
    void configChanged();
    void updateNv();

    void setupPattern();

private:
    String _name;
    ConfigBase* _pHwConfig;
    uint8_t _ledPin;
    bool _isSetup;
    bool _isSleeping;

    bool _ledOn;
    uint8_t _stripBrightness;
    String _pattern;
    String _patternParams;


    int _code;
    bool _statusPatternPlaying;

    ConfigBase& _ledNvValues;

    // NeoPixelBus
    uint16_t _pixelCount;
    NeoPixelBusLg<NeoGrbwFeature, NeoEsp8266Uart1Sk6812Method>* _pStrip = NULL;

    // LED Pattern
    PatternBase* _activePattern = NULL;
    PatternBase* _previousPattern = NULL;
};