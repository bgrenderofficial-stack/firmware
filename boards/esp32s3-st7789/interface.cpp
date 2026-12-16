#include "core/powerSave.h"
#include <interface.h>
#include "hal/inputs/buttons.h"

static DeviceButtons buttonsCfg() {
    return DeviceButtons{PREV_BTN, NEXT_BTN};
}

void _early_setup_gpio() {
    pinMode(46, OUTPUT);
    digitalWrite(46, HIGH); // SD card CS
    pinMode(10, OUTPUT);
    digitalWrite(10, HIGH); // CC1101 CS
    pinMode(14, OUTPUT);
    digitalWrite(14, HIGH); // NRF24L01 CS
    pinMode(7, OUTPUT);
    digitalWrite(7, LOW); // NRF24L01 CE
}

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)46}; // sda, scl (Grove)
    bruceConfigPins.rfTx = 3;
    bruceConfigPins.rfRx = 46;
    bruceConfigPins.irTx = 1;
    bruceConfigPins.irRx = 2;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.uart_bus = {(gpio_num_t)44, (gpio_num_t)43};   // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)44, (gpio_num_t)43};    // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)44, (gpio_num_t)43}; // rx, tx (CH9329)

    // Keep the generic SPI bus clear of the dedicated CC1101 and NRF24L01 buses.
    bruceConfigPins.outer_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, GPIO_NUM_NC
    }; // sck,miso,mosi,cs
    bruceConfigPins.PN532_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, GPIO_NUM_NC
    }; // sck,miso,mosi,cs
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)19, (gpio_num_t)47, (gpio_num_t)38, (gpio_num_t)10, (gpio_num_t)9, GPIO_NUM_NC
    }; // sck,miso,mosi,cs,gdo0,gdo2
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)42, (gpio_num_t)40, (gpio_num_t)41, (gpio_num_t)14, (gpio_num_t)7
    }; // sck,miso,mosi,cs,ce

    hal_buttons_init(buttonsCfg(), 2);
    pinMode(PREV_BTN, INPUT_PULLUP);
    pinMode(SEL_BTN, INPUT_PULLUP);
    pinMode(NEXT_BTN, INPUT_PULLUP);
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
    constexpr uint32_t kDebounceMs = 180;
    constexpr uint32_t kComboWindowMs = 60;

    struct ButtonState {
        bool rawDown = false;
        bool down = false;
        uint32_t rawChangedAt = 0;
        uint32_t pressedAt = 0;
    };

    static ButtonState left;
    static ButtonState right;
    static ButtonState select;
    static bool comboActive = false;

    const uint32_t now = millis();

    auto updateState = [now](int pin, ButtonState &state) {
        const bool rawDown = digitalRead(pin) == LOW;
        if (rawDown != state.rawDown) {
            state.rawDown = rawDown;
            state.rawChangedAt = now;
            if (rawDown) state.pressedAt = now;
        }
        if (state.rawDown != state.down && now - state.rawChangedAt >= kDebounceMs) {
            state.down = state.rawDown;
            return state.down;
        }
        return false;
    };

    const bool leftPressed = updateState(PREV_BTN, left);
    const bool rightPressed = updateState(NEXT_BTN, right);
    const bool selectPressed = updateState(SEL_BTN, select);
    bool anyKeyDown = leftPressed || rightPressed || selectPressed;

    if (!comboActive && (leftPressed || rightPressed) && left.rawDown && right.rawDown) {
        const uint32_t pressDelta = left.pressedAt > right.pressedAt
                                        ? left.pressedAt - right.pressedAt
                                        : right.pressedAt - left.pressedAt;
        if (pressDelta <= kComboWindowMs) {
            comboActive = true;
            EscPress = true;
            PrevPress = false;
            DownPress = false;
            NextPress = false;
            UpPress = false;
        }
    } else if (!comboActive) {
        if (leftPressed) {
            PrevPress = true;
            DownPress = true;
        }
        if (rightPressed) {
            NextPress = true;
            UpPress = true;
        }
    }

    if (selectPressed) {
        SelPress = true;
    }

    if (anyKeyDown) {
        AnyKeyPress = true;
        wakeUpScreen();
    }

    if (comboActive) {
        if (!left.down && !right.down) {
            comboActive = false;
        }
    }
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
