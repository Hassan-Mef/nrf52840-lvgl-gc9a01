/****************************************************************************************************
*                                                                                                  *
* FILENAME : main.c                                                                                *
* DESCRIPTION : GC9A01 display and LVGL text demonstration.                                          *
*                                                                                                  *
* NOTES : Uses a partial LVGL buffer and custom SPI flush callback.                                  *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <lvgl.h>

#include "Display.h"

#define DISPLAY_WIDTH 240
#define DISPLAY_HEIGHT 240

static void Lvgl_FlushCallback(lv_display_t *display,
                               const lv_area_t *area,
                               uint8_t *pixel_map)
{
    int width = area->x2 - area->x1 + 1;
    int height = area->y2 - area->y1 + 1;
    size_t bytes = (size_t)width * (size_t)height * 2U;

    (void)Display_SetWindow((uint16_t)area->x1, (uint16_t)area->y1,
                            (uint16_t)area->x2, (uint16_t)area->y2);
    (void)Display_StartPixelWrite();
    (void)Display_WritePixels(pixel_map, bytes);
    lv_display_flush_ready(display);
}

int main(void)
{
    static uint8_t buffer[DISPLAY_WIDTH * 20 * 2];

    Display_Init();
    lv_init();

    lv_display_t *display = lv_display_create(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    if (display == NULL)
    {
        printk("LVGL display creation failed\n");
        return 0;
    }

    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565_SWAPPED);
    lv_display_set_flush_cb(display, Lvgl_FlushCallback);
    lv_display_set_buffers(display, buffer, NULL, sizeof(buffer),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Hello nRF52840!");
    lv_obj_set_style_text_color(label, lv_color_white(), 0);
    lv_obj_center(label);
    lv_refr_now(display);

    while (1)
    {
        lv_timer_handler();
        k_msleep(10);
    }
}
