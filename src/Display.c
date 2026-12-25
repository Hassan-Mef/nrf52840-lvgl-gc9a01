/***************************************************************************************************
* FILENAME : Display.c                                                      
* DESCRIPTION : Implementation for GC9A01 TFT display control.              
*                                                                           
* NOTES :                                                                   
*                                                                           
* AUTHOR : Hassan Mehmood                                                   
***************************************************************************************************/

/*************************************** Header Inclusion *****************************************/


#include "Display.h"

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/spi.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>



/******************************************* Globals **********************************************/

static const struct device *spi_dev =
    DEVICE_DT_GET(DT_NODELABEL(arduino_spi));

static const struct device *gpio1 =
    DEVICE_DT_GET(DT_NODELABEL(gpio1));

static const struct spi_config spi_cfg = {
    .frequency = 8000000,
    .operation = SPI_WORD_SET(8) |
                 SPI_TRANSFER_MSB,
    .slave = 0,
};


/************************************* Function Implementations ***********************************/

/**
 * @brief Gc9a01_WriteCommand : Sends a command to the GC9A01 display.
 *
 * @param command : Command byte to send.
 *
 * @return 0 on success, negative error code on failure.
 */
static int Gc9a01_WriteCommand(uint8_t command)
{
    int ret;

    gpio_pin_set(gpio1, 11, 0);
    gpio_pin_set(gpio1, 12, 0);

    struct spi_buf buf = {
        .buf = &command,
        .len = 1,
    };

    struct spi_buf_set tx = {
        .buffers = &buf,
        .count = 1,
    };

    ret = spi_write(spi_dev, &spi_cfg, &tx);

    gpio_pin_set(gpio1, 12, 1);

    return ret;
}

/**
 * @brief Gc9a01_WriteData : Sends data to the GC9A01 display.
 *
 * @param data : Pointer to the data buffer.
 * @param len  : Number of bytes to send.
 *
 * @return 0 on success, negative error code on failure.
 */
static int Gc9a01_WriteData(const uint8_t *data, size_t len)
{
    int ret;

    gpio_pin_set(gpio1, 11, 1);
    gpio_pin_set(gpio1, 12, 0);

    struct spi_buf buf = {
        .buf = (void *)data,
        .len = len,
    };

    struct spi_buf_set tx = {
        .buffers = &buf,
        .count = 1,
    };

    ret = spi_write(spi_dev, &spi_cfg, &tx);

    gpio_pin_set(gpio1, 12, 1);

    return ret;
}

/**
 * @brief Gc9a01_WriteU16 : Sends a 16-bit value to the GC9A01 display.
 *
 * @param value : 16-bit value to send.
 *
 * @return 0 on success, negative error code on failure.
 */
static int Gc9a01_WriteU16(uint16_t value)
{
    uint8_t data[2];

    data[0] = value >> 8;
    data[1] = value & 0xFF;

    return Gc9a01_WriteData(data, 2);
}

/**
 * @brief Gc9a01_SetWindow : Sets the drawing area on the GC9A01 display.
 *
 * @param x_start : Starting X coordinate.
 * @param y_start : Starting Y coordinate.
 * @param x_end   : Ending X coordinate.
 * @param y_end   : Ending Y coordinate.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_SetWindow(uint16_t x_start,
                            uint16_t y_start,
                            uint16_t x_end,
                            uint16_t y_end)
{
    int ret;

    /* Set column address */
    ret = Gc9a01_WriteCommand(0x2A);

    if (ret != 0)
    {
        return ret;
    }

    ret = Gc9a01_WriteU16(x_start);

    if (ret != 0)
    {
        return ret;
    }

    ret = Gc9a01_WriteU16(x_end);

    if (ret != 0)
    {
        return ret;
    }

    /* Set row address */
    ret = Gc9a01_WriteCommand(0x2B);

    if (ret != 0)
    {
        return ret;
    }

    ret = Gc9a01_WriteU16(y_start);

    if (ret != 0)
    {
        return ret;
    }

    ret = Gc9a01_WriteU16(y_end);

    if (ret != 0)
    {
        return ret;
    }

    return 0;
}

/**
 * @brief Gc9a01_WritePixels : Writes pixel data to the GC9A01 display.
 *
 * @param pixels : Pointer to the pixel data buffer.
 * @param len    : Number of bytes to send.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_WritePixels(const uint8_t *pixels, size_t len)
{
    int ret;

    gpio_pin_set(gpio1, 11, 1);
    gpio_pin_set(gpio1, 12, 0);

    struct spi_buf buf = {
        .buf = (void *)pixels,
        .len = len,
    };

    struct spi_buf_set tx = {
        .buffers = &buf,
        .count = 1,
    };

    ret = spi_write(spi_dev, &spi_cfg, &tx);

    gpio_pin_set(gpio1, 12, 1);

    return ret;
}


/**
 * @brief Gc9a01_VendorInit : Applies the GC9A01 vendor initialization.
 *
 * @return void
 */
static void Gc9a01_VendorInit(void)
{
    uint8_t data[12];

    Gc9a01_WriteCommand(0xFE);
    Gc9a01_WriteCommand(0xEF);

    data[0] = 0x14;
    Gc9a01_WriteCommand(0xEB);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x60;
    Gc9a01_WriteCommand(0x84);
    Gc9a01_WriteData(data, 1);

    data[0] = 0xFF;
    Gc9a01_WriteCommand(0x85);
    Gc9a01_WriteData(data, 1);

    Gc9a01_WriteCommand(0x86);
    Gc9a01_WriteData(data, 1);

    Gc9a01_WriteCommand(0x87);
    Gc9a01_WriteData(data, 1);

    Gc9a01_WriteCommand(0x8E);
    Gc9a01_WriteData(data, 1);

    Gc9a01_WriteCommand(0x8F);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x0A;
    Gc9a01_WriteCommand(0x88);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x23;
    Gc9a01_WriteCommand(0x89);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x00;
    Gc9a01_WriteCommand(0x8A);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x80;
    Gc9a01_WriteCommand(0x8B);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x01;
    Gc9a01_WriteCommand(0x8C);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x03;
    Gc9a01_WriteCommand(0x8D);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x08;
    data[1] = 0x08;
    data[2] = 0x08;
    data[3] = 0x08;
    Gc9a01_WriteCommand(0x90);
    Gc9a01_WriteData(data, 4);

    data[0] = 0x60;
    data[1] = 0x01;
    data[2] = 0x04;
    Gc9a01_WriteCommand(0xFF);
    Gc9a01_WriteData(data, 3);

    data[0] = 0x13;
    Gc9a01_WriteCommand(0xC3);
    Gc9a01_WriteData(data, 1);

    Gc9a01_WriteCommand(0xC4);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x30;
    Gc9a01_WriteCommand(0xC9);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x11;
    Gc9a01_WriteCommand(0xBE);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x10;
    data[1] = 0x0E;
    Gc9a01_WriteCommand(0xE1);
    Gc9a01_WriteData(data, 2);

    data[0] = 0x21;
    data[1] = 0x0C;
    data[2] = 0x02;
    Gc9a01_WriteCommand(0xDF);
    Gc9a01_WriteData(data, 3);

    data[0] = 0x45;
    data[1] = 0x09;
    data[2] = 0x08;
    data[3] = 0x08;
    data[4] = 0x26;
    data[5] = 0x2A;
    Gc9a01_WriteCommand(0xF0);
    Gc9a01_WriteData(data, 6);

    data[0] = 0x43;
    data[1] = 0x70;
    data[2] = 0x72;
    data[3] = 0x36;
    data[4] = 0x37;
    data[5] = 0x6F;
    Gc9a01_WriteCommand(0xF1);
    Gc9a01_WriteData(data, 6);

    data[0] = 0x45;
    data[1] = 0x09;
    data[2] = 0x08;
    data[3] = 0x08;
    data[4] = 0x26;
    data[5] = 0x2A;
    Gc9a01_WriteCommand(0xF2);
    Gc9a01_WriteData(data, 6);

    data[0] = 0x43;
    data[1] = 0x70;
    data[2] = 0x72;
    data[3] = 0x36;
    data[4] = 0x37;
    data[5] = 0x6F;
    Gc9a01_WriteCommand(0xF3);
    Gc9a01_WriteData(data, 6);

    data[0] = 0x1B;
    data[1] = 0x0B;
    Gc9a01_WriteCommand(0xED);
    Gc9a01_WriteData(data, 2);

    data[0] = 0x77;
    Gc9a01_WriteCommand(0xAE);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x63;
    Gc9a01_WriteCommand(0xCD);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x07;
    data[1] = 0x07;
    data[2] = 0x04;
    data[3] = 0x0E;
    data[4] = 0x0F;
    data[5] = 0x09;
    data[6] = 0x07;
    data[7] = 0x08;
    data[8] = 0x03;
    Gc9a01_WriteCommand(0x70);
    Gc9a01_WriteData(data, 9);

    data[0] = 0x34;
    Gc9a01_WriteCommand(0xE8);
    Gc9a01_WriteData(data, 1);

    data[0] = 0x38;
    data[1] = 0x0B;
    data[2] = 0x6D;
    data[3] = 0x6D;
    data[4] = 0x39;
    data[5] = 0xF0;
    data[6] = 0x6D;
    data[7] = 0x6D;
    Gc9a01_WriteCommand(0x60);
    Gc9a01_WriteData(data, 8);

    data[0] = 0x38;
    data[1] = 0xF4;
    data[2] = 0x6D;
    data[3] = 0x6D;
    data[4] = 0x38;
    data[5] = 0xF7;
    data[6] = 0x6D;
    data[7] = 0x6D;
    Gc9a01_WriteCommand(0x61);
    Gc9a01_WriteData(data, 8);

    data[0] = 0x38;
    data[1] = 0x0D;
    data[2] = 0x71;
    data[3] = 0xED;
    data[4] = 0x70;
    data[5] = 0x70;
    data[6] = 0x38;
    data[7] = 0x0F;
    data[8] = 0x71;
    data[9] = 0xEF;
    data[10] = 0x70;
    data[11] = 0x70;
    Gc9a01_WriteCommand(0x62);
    Gc9a01_WriteData(data, 12);

    data[0] = 0x38;
    data[1] = 0x11;
    data[2] = 0x71;
    data[3] = 0xF1;
    data[4] = 0x70;
    data[5] = 0x70;
    data[6] = 0x38;
    data[7] = 0x13;
    data[8] = 0x71;
    data[9] = 0xF3;
    data[10] = 0x70;
    data[11] = 0x70;
    Gc9a01_WriteCommand(0x63);
    Gc9a01_WriteData(data, 12);

    data[0] = 0x28;
    data[1] = 0x29;
    data[2] = 0xF1;
    data[3] = 0x01;
    data[4] = 0xF1;
    data[5] = 0x00;
    data[6] = 0x07;
    Gc9a01_WriteCommand(0x64);
    Gc9a01_WriteData(data, 7);

    data[0] = 0x3C;
    data[1] = 0x00;
    data[2] = 0xCD;
    data[3] = 0x67;
    data[4] = 0x45;
    data[5] = 0x45;
    data[6] = 0x10;
    data[7] = 0x00;
    data[8] = 0x00;
    data[9] = 0x00;
    Gc9a01_WriteCommand(0x66);
    Gc9a01_WriteData(data, 10);

    data[0] = 0x00;
    data[1] = 0x3C;
    data[2] = 0x00;
    data[3] = 0x00;
    data[4] = 0x00;
    data[5] = 0x01;
    data[6] = 0x54;
    data[7] = 0x10;
    data[8] = 0x32;
    data[9] = 0x98;
    Gc9a01_WriteCommand(0x67);
    Gc9a01_WriteData(data, 10);

    data[0] = 0x10;
    data[1] = 0x45;
    data[2] = 0x80;
    data[3] = 0x00;
    data[4] = 0x00;
    data[5] = 0x4E;
    data[6] = 0x00;
    Gc9a01_WriteCommand(0x74);
    Gc9a01_WriteData(data, 7);

    data[0] = 0x3E;
    data[1] = 0x07;
    Gc9a01_WriteCommand(0x98);
    Gc9a01_WriteData(data, 2);

    Gc9a01_WriteCommand(0x99);
    Gc9a01_WriteData(data, 2);
}

/**
 * @brief Display_StartPixelWrite : Starts a pixel write operation.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_StartPixelWrite(void)
{
    return Gc9a01_WriteCommand(0x2C);
}

/**
 * @brief Display_Init : Initializes the GC9A01 TFT display.
 *
 * @return void
 */
void Display_Init(void)
{
    uint8_t madctl = 0x48;
    uint8_t pixel_format = 0x55;

    if (!device_is_ready(spi_dev) ||
        !device_is_ready(gpio1))
    {
        return;
    }

    /* Configure RST, DC and CS */
    gpio_pin_configure(gpio1, 10, GPIO_OUTPUT);
    gpio_pin_configure(gpio1, 11, GPIO_OUTPUT);
    gpio_pin_configure(gpio1, 12, GPIO_OUTPUT);

    /* Initial states */
    gpio_pin_set(gpio1, 12, 1);
    gpio_pin_set(gpio1, 11, 1);

    /* Hardware reset */
    gpio_pin_set(gpio1, 10, 0);
    k_msleep(10);

    gpio_pin_set(gpio1, 10, 1);
    k_msleep(120);

    /* Sleep Out */
    Gc9a01_WriteCommand(0x11);
    k_msleep(100);

    /* MADCTL */
    Gc9a01_WriteCommand(0x36);
    Gc9a01_WriteData(&madctl, 1);

    /* RGB565 */
    Gc9a01_WriteCommand(0x3A);
    Gc9a01_WriteData(&pixel_format, 1);

    /* Vendor initialization */
    Gc9a01_VendorInit();

    /* Display inversion */
    Gc9a01_WriteCommand(0x21);

    /* Display ON */
    Gc9a01_WriteCommand(0x29);
}