#include "main.h"
#include "api_ymodem.h"
#include "api_uart.h"
#include "app_boot.h"
#include "api_start.h"

#define UART_DEVICE_NODE DT_CHOSEN(zephyr_console)
const struct device *const console_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

int main(void)
{
    main_start();
}