#pragma once

#include "LEDStrip.h"
#include "BfWiFiManager.h"

class ButtonManager
{
private:
    ConfigBase* _pConfig;
    BfWiFiManager& _wifiManager;
    LEDStrip& _ledStrip;

    // Config variables
    String _name;
    int _buttonPin;
    int _ledPin;
    bool _ledVal = false;           // is the led lit
    bool _isSetup = false;          // has module setup been run?

    // Button Timing
    int _debounce = 20;              // ms debounce period
    int _DCGap = 250;                // max ms between clicks for double click event
    int _holdTime = 1000;            // ms hold period
    int _longHoldTime = 3000;        // ms long hold period

    // Button variables
    bool _buttonVal = HIGH;          // value read from the button pin
    bool _buttonLast = HIGH;         // buffered value of the button's previous state
    bool _DCwaiting = false;         // waiting for a double click (down)
    bool _DConUp = false;            // register a double click on next release, or wait and click
    bool _singleOk = true;           // is it OK to do a single click action
    long _downTime = -1;             // time the button was pressed down
    long _upTime = -1;               // time the button was released
    bool _ignoreUp = false;          // ignore the button release because click+hold was triggered
    bool _waitForUp = false;         // when held, whether to wait for the up event
    bool _holdEventPast = false;     // has the hold event happened already
    bool _longHoldEventPast = false; // has the long hold event happened already

    int checkButton();
    void clickEvent();
    void doubleClickEvent();
    void holdEvent();
    void longHoldEvent();

    void configChanged();

public:
    ButtonManager(BfWiFiManager &wifiManager, LEDStrip& ledStrip);

    void setup(ConfigBase* pConfigBase, const char* buttonName);
    void service();
};