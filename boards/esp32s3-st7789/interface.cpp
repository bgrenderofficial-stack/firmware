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
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)46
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
    constexpr uint32_t kDirectionalDebounceMs = 160;
    constexpr uint32_t kSelectDebounceMs = 30;
    constexpr uint32_t kLongSelectMs = 2000;

    struct ButtonState {
        bool rawDown = false;
        bool down = false;
        uint32_t rawChangedAt = 0;
        uint32_t pressedAt = 0;
        bool longPressTriggered = false;
    };

    static ButtonState left;
    static ButtonState right;
    static ButtonState select;

    const uint32_t now = millis();

    auto updateState = [now](int pin, ButtonState &state, uint32_t debounceMs) {
        const bool rawDown = digitalRead(pin) == LOW;
        if (rawDown != state.rawDown) {
            state.rawDown = rawDown;
            state.rawChangedAt = now;
            if (rawDown) {
                state.pressedAt = now;
                state.longPressTriggered = false;
            }
        }
        if (state.rawDown != state.down && now - state.rawChangedAt >= debounceMs) {
            state.down = state.rawDown;
            return state.down ? 1 : -1;
        }
        return 0;
    };

    const int leftEvent = updateState(PREV_BTN, left, kDirectionalDebounceMs);
    const int rightEvent = updateState(NEXT_BTN, right, kDirectionalDebounceMs);
    const int selectEvent = updateState(SEL_BTN, select, kSelectDebounceMs);
    const bool leftPressed = leftEvent == 1;
    const bool rightPressed = rightEvent == 1;
    const bool selectPressed = selectEvent == 1;
    bool backPressed = false;

    if (leftPressed) PrevPress = true;
    if (rightPressed) NextPress = true;

    if (select.down && !select.longPressTriggered && now - select.pressedAt >= kLongSelectMs) {
        EscPress = true;
        select.longPressTriggered = true;
        backPressed = true;
    }
    if (selectEvent == -1) {
        const uint32_t heldMs = select.rawChangedAt - select.pressedAt;
        if (select.longPressTriggered || heldMs >= kLongSelectMs) {
            if (!select.longPressTriggered) {
                EscPress = true;
                backPressed = true;
            }
            select.longPressTriggered = true;
        } else {
            SelPress = true;
        }
    }

    if (leftPressed || rightPressed || selectPressed || selectEvent == -1 || backPressed) {
        AnyKeyPress = true;
        wakeUpScreen();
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
