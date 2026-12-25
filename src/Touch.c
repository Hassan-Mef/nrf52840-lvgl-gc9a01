/****************************************************************************************************
*                                                                                                  *
* FILENAME : Touch.c                                                                               *
* DESCRIPTION : Implementation for touch sensor control.                                            *
*                                                                                                  *
* NOTES : Touch sensor output is connected to P0.11.                                                *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#include "Touch.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

#define TOUCH_PIN 11

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));

/**
 * @brief Touch_Init : Initializes the touch sensor GPIO.
 *
 * @return void
 */
void Touch_Init(void)
{
    int ret;

    if (!device_is_ready(gpio0))
    {
        printk("Touch GPIO controller is not ready\n");
        return;
    }

    ret = gpio_pin_configure(gpio0, TOUCH_PIN, GPIO_INPUT);
    if (ret < 0)
    {
        printk("Touch GPIO configuration failed: %d\n", ret);
        return;
    }

    printk("Touch GPIO initialized\n");
}

/**
 * @brief Touch_GetState : Reads the current touch sensor state.
 *
 * @return int : Current digital input state, or a negative error code.
 */
int Touch_GetState(void)
{
    return gpio_pin_get(gpio0, TOUCH_PIN);
}
