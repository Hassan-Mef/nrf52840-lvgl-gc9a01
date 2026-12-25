/****************************************************************************************************
*                                                                                                  *
* FILENAME : main.c                                                                                *
* DESCRIPTION : Initial nRF52840 application entry point.                                            *
*                                                                                                  *
* NOTES : Initial project scaffold.                                                                 *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("nRF52840 display project started\\n");

    while (1)
    {
        k_msleep(1000);
    }

    return 0;
}
