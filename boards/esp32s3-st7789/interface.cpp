#include "core/powerSave.h"
#include <interface.h>
#include "hal/inputs/buttons.h"

static DeviceButtons buttonsCfg() {
    return DeviceButtons{PREV_BTN, NEXT_BTN};
}

void _early_setup_gpio() {
    pinMode(SDCARD_CS, OUTPUT);
    digitalWrite(SDCARD_CS, HIGH);
    pinMode(CC1101_CS, OUTPUT);
    digitalWrite(CC1101_CS, HIGH);
    pinMode(NRF24_CS, OUTPUT);
    digitalWrite(NRF24_CS, HIGH);
    pinMode(NRF24_CE, OUTPUT);
    digitalWrite(NRF24_CE, LOW);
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

    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)SDCARD_SCK, (gpio_num_t)SDCARD_MISO, (gpio_num_t)SDCARD_MOSI, (gpio_num_t)SDCARD_CS
    }; // sck,miso,mosi,cs
    // Generic SPI and PN532 share the SD card's SPI route.
    bruceConfigPins.outer_bus = bruceConfigPins.SDCARD_bus;
    bruceConfigPins.outer_bus.cs = GPIO_NUM_NC;
    bruceConfigPins.PN532_bus = bruceConfigPins.SDCARD_bus;
    bruceConfigPins.PN532_bus.cs = GPIO_NUM_NC;
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)CC1101_SCK, (gpio_num_t)CC1101_MISO, (gpio_num_t)CC1101_MOSI, (gpio_num_t)CC1101_CS,
        (gpio_num_t)CC1101_IO0, GPIO_NUM_NC
    }; // sck,miso,mosi,cs,gdo0,gdo2
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)NRF24_SCK, (gpio_num_t)NRF24_MISO, (gpio_num_t)NRF24_MOSI, (gpio_num_t)NRF24_CS,
        (gpio_num_t)NRF24_CE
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
