#include "sdkconfig.h"
#include <stddef.h>

#include <btstack_port_esp32.h>
#include <btstack_run_loop.h>
#include <btstack_stdio_esp32.h>

#include <arduino_platform.h>
#include <uni.h>

void app_main(void) {
#ifndef CONFIG_ESP_CONSOLE_UART_NONE
#ifndef CONFIG_BLUEPAD32_USB_CONSOLE_ENABLE
    btstack_stdio_init();
#endif
#endif
    // BTstack owns the Bluetooth controller and its run loop on CPU0.
    // The Bluepad32 Arduino platform starts the Arduino setup()/loop() task
    // on CPU1 after Bluepad32 initialization completes.
    btstack_init();
    uni_platform_set_custom(get_arduino_platform());
    uni_init(0, NULL);
    btstack_run_loop_execute();
}
