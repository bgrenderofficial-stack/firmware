#include "core/powerSave.h"
#include <interface.h>
#include "hal/inputs/buttons.h"

static DeviceButtons buttonsCfg() {
    return DeviceButtons{PREV_BTN, NEXT_BTN, UP_BTN, DW_BTN, SEL_BTN, BACK_BTN, true, false};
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

    hal_buttons_init(buttonsCfg(), 6);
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
                                                                    void InputHandler(void) { hal_buttons_poll_6(buttonsCfg()); }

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
