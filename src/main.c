/****************************************************************************************************
*                                                                                                  *
* FILENAME : main.c                                                                                *
* DESCRIPTION : Application entry point for the nRF52840 TFT face demonstration.                    *
*                                                                                                  *
* NOTES : LVGL renders to the GC9A01 through the Display module.                                    *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <lvgl.h>

#include "Display.h"
#include "Face.h"
#include "Touch.h"

#define DISPLAY_WIDTH 240
#define DISPLAY_HEIGHT 240
#define LVGL_BUFFER_LINES 20

static lv_display_t *lv_disp;
static uint8_t lvgl_buffer[DISPLAY_WIDTH * LVGL_BUFFER_LINES * 2];

static void Lvgl_FlushCallback(lv_display_t *display,
                               const lv_area_t *area,
                               uint8_t *pixel_map)
{
    int width = area->x2 - area->x1 + 1;
    int height = area->y2 - area->y1 + 1;
    size_t pixel_bytes = (size_t)width * (size_t)height * 2U;

    (void)Display_SetWindow((uint16_t)area->x1, (uint16_t)area->y1,
                            (uint16_t)area->x2, (uint16_t)area->y2);
    (void)Display_StartPixelWrite();
    (void)Display_WritePixels(pixel_map, pixel_bytes);
    lv_display_flush_ready(display);
}

static int Lvgl_DisplayInit(void)
{
    lv_init();

    lv_disp = lv_display_create(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    if (lv_disp == NULL)
    {
        printk("LVGL display creation failed\n");
        return -1;
    }

    lv_display_set_color_format(lv_disp, LV_COLOR_FORMAT_RGB565_SWAPPED);
    lv_display_set_flush_cb(lv_disp, Lvgl_FlushCallback);
    lv_display_set_buffers(lv_disp, lvgl_buffer, NULL, sizeof(lvgl_buffer),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    return 0;
}

int main(void)
{
    int touch_state;
    int previous_touch_state = 0;

    printk("nRF52840 GC9A01 face demo\n");

    Display_Init();
    Touch_Init();

    if (Lvgl_DisplayInit() < 0)
    {
        return 0;
    }

    Face_Init();
    Face_PlayAnimation(FACE_ANIMATION_BLINK);
    lv_refr_now(lv_disp);

    while (1)
    {
        Face_Update();
        touch_state = Touch_GetState();

        if (touch_state >= 0 && touch_state != previous_touch_state)
        {
            Face_SetExpression(touch_state ? FACE_EXPRESSION_TOUCHED :
                                             FACE_EXPRESSION_NORMAL);
            previous_touch_state = touch_state;
        }

        lv_refr_now(lv_disp);
        lv_timer_handler();
        k_msleep(20);
    }

    return 0;
}
