#include "core/powerSave.h"
#include <interface.h>
#include "hal/inputs/buttons.h"

static DeviceButtons buttonsCfg() {
    return DeviceButtons{PREV_BTN, NEXT_BTN};
}

void _early_setup_gpio() {
    pinMode(10, OUTPUT);
    digitalWrite(10, HIGH); // CC1101 CS
    pinMode(14, OUTPUT);
    digitalWrite(14, HIGH); // NRF24L01 CS
    pinMode(8, OUTPUT);
    digitalWrite(8, LOW); // NRF24L01 CE
    pinMode(46, OUTPUT);
    digitalWrite(46, HIGH); // SD card CS
}

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)46}; // sda, scl (Grove); GPIO8 is shared with NRF24 CE
    bruceConfigPins.rfTx = 3;
    bruceConfigPins.rfRx = 46;
    bruceConfigPins.irTx = 1;
    bruceConfigPins.irRx = 2;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.uart_bus = {(gpio_num_t)46, (gpio_num_t)8};   // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)46, (gpio_num_t)8};    // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)46, (gpio_num_t)8}; // rx, tx (CH9329)

    // Radio modules share a separate SPI bus; keep it clear of the display and module controls.
    bruceConfigPins.outer_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, GPIO_NUM_NC
    }; // sck,miso,mosi,cs
    bruceConfigPins.PN532_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, GPIO_NUM_NC
    }; // sck,miso,mosi,cs
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10, (gpio_num_t)9, GPIO_NUM_NC
    }; // sck,miso,mosi,cs,gdo0,gdo2
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)14, (gpio_num_t)8
    }; // sck,miso,mosi,cs,ce

    hal_buttons_init(buttonsCfg(), 2);
    pinMode(SEL_BTN, INPUT_PULLUP);
}

void _late_setup_gpio() {
    if (bruceConfig.startupApp == "WebUI") bruceConfig.setStartupApp("");
}

                                                                    /*********************************************************************
                                                                    ** Function: setBrightness
                                                                    ** location: settings.cpp
                                                                    ** set brightness value
                                                                    **********************************************************************/
                                                                    void _setBrightness(uint8_t brightval) {}

                                                                    /*********************************************************************
                                                                    ** Function: InputHandler
                                                                    ** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
                                                                    **********************************************************************/
void InputHandler(void) {
    constexpr uint32_t kDebounceMs = 15;
    constexpr uint32_t kComboWindowMs = 80;
    constexpr uint32_t kLongPressMs = 350;

    struct ButtonState {
        bool raw = false;
        bool down = false;
        bool pending = false;
        bool combo = false;
        bool longPressSent = false;
        uint32_t rawChangedAt = 0;
        uint32_t pressedAt = 0;
        uint32_t releasedAt = 0;
    };

    static ButtonState left;
    static ButtonState right;
    static ButtonState select;
    static bool comboActive = false;

    const uint32_t now = millis();

    auto updateState = [now](int pin, ButtonState &state) {
        const bool rawDown = digitalRead(pin) == LOW;
        if (rawDown != state.raw) {
            state.raw = rawDown;
            state.rawChangedAt = now;
        }
        if (state.raw != state.down && now - state.rawChangedAt >= kDebounceMs) {
            state.down = state.raw;
            return true;
        }
        return false;
    };

    const bool leftChanged = updateState(PREV_BTN, left);
    const bool rightChanged = updateState(NEXT_BTN, right);
    const bool selectChanged = updateState(SEL_BTN, select);
    bool anyKeyDown = false;

    if (leftChanged && left.down) {
        left.pressedAt = now;
        left.pending = true;
        left.longPressSent = false;
        left.combo = false;
        anyKeyDown = true;
        if (right.pending && now - right.pressedAt <= kComboWindowMs) {
            left.combo = right.combo = true;
            left.pending = right.pending = false;
            comboActive = true;
            EscPress = true;
        }
    } else if (leftChanged) {
        left.releasedAt = now;
    }

    if (rightChanged && right.down) {
        right.pressedAt = now;
        right.pending = true;
        right.longPressSent = false;
        right.combo = false;
        anyKeyDown = true;
        if (left.pending && now - left.pressedAt <= kComboWindowMs) {
            left.combo = right.combo = true;
            left.pending = right.pending = false;
            comboActive = true;
            EscPress = true;
        }
    } else if (rightChanged) {
        right.releasedAt = now;
    }

    if (selectChanged && select.down) {
        SelPress = true;
        anyKeyDown = true;
    }

    if (anyKeyDown) {
        AnyKeyPress = true;
        wakeUpScreen();
    }

    if (comboActive) {
        if (!left.down && !right.down) {
            comboActive = false;
            left.combo = right.combo = false;
            left.pending = right.pending = false;
        }
        return;
    }

    auto handleNavigation = [now](ButtonState &state, bool isLeft) {
        if (!state.pending || state.combo || now - state.pressedAt <= kComboWindowMs) return;

        const uint32_t heldMs = state.down ? now - state.pressedAt : state.releasedAt - state.pressedAt;
        if (heldMs >= kLongPressMs) {
            if (!state.longPressSent) {
                if (isLeft) UpPress = true;
                else DownPress = true;
                state.longPressSent = true;
                state.pending = false;
                AnyKeyPress = true;
            }
        } else if (!state.down) {
            if (isLeft) PrevPress = true;
            else NextPress = true;
            state.pending = false;
            AnyKeyPress = true;
        }
    };

    handleNavigation(left, true);
    handleNavigation(right, false);
}

                                                                    /*********************************************************************
                                                                    ** Function: powerOff
                                                                    ** location: mykeyboard.cpp
                                                                    ** Turns off the device (or try to)
                                                                    **********************************************************************/
                                                                    void powerOff() {}

                                                                    /*********************************************************************
                                                                    ** Function: checkReboot
                                                                    ** location: mykeyboard.cpp
                                                                    ** Btn logic to turnoff the device (name is odd btw)
                                                                    **********************************************************************/
                                                                    void checkReboot() {}
