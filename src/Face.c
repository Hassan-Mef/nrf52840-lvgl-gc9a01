/****************************************************************************************************
*                                                                                                  *
* FILENAME : Face.c                                                                                *
* DESCRIPTION : Bot face rendering and non-blocking animation implementation.                      *
*                                                                                                  *
* NOTES : The blink test animates the left eye only.                                                *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#include "Face.h"

#include <zephyr/kernel.h>
#include <lvgl.h>

#define EYE_WIDTH 70
#define EYE_HEIGHT 90
#define LEFT_EYE_X 45
#define RIGHT_EYE_X 125
#define EYE_CENTER_Y 120
#define EYE_MIN_HEIGHT 8

static lv_obj_t *left_eye;
static lv_obj_t *right_eye;
static lv_obj_t *mouth;
static FaceAnimation active_animation = FACE_ANIMATION_NONE;
static int64_t animation_start_time;

static void Face_CreateEye(lv_obj_t *eye, int x, int y)
{
    lv_obj_set_size(eye, EYE_WIDTH, EYE_HEIGHT);
    lv_obj_set_pos(eye, x, y);
    lv_obj_set_style_bg_color(eye, lv_color_hex(0x6FAED0), 0);
    lv_obj_set_style_radius(eye, 35, 0);
    lv_obj_set_style_border_width(eye, 0, 0);
    lv_obj_set_style_pad_all(eye, 0, 0);
}

/** @brief Face_Init : Creates the default bot face. */
void Face_Init(void)
{
    lv_obj_t *screen = lv_screen_active();

    lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);

    left_eye = lv_obj_create(screen);
    Face_CreateEye(left_eye, LEFT_EYE_X, 75);

    right_eye = lv_obj_create(screen);
    Face_CreateEye(right_eye, RIGHT_EYE_X, 75);

    mouth = lv_arc_create(screen);
    lv_obj_set_size(mouth, 45, 30);
    lv_obj_set_pos(mouth, 97, 185);
    lv_arc_set_angles(mouth, 180, 359);
    lv_arc_set_rotation(mouth, 180);
    lv_obj_set_style_arc_opa(mouth, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_arc_width(mouth, 4, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(mouth, lv_color_hex(0xFF0000),
                               LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(mouth, LV_OPA_TRANSP, LV_PART_KNOB);
}

/** @brief Face_SetExpression : Applies a static face expression. */
void Face_SetExpression(FaceExpression expression)
{
    if (expression == FACE_EXPRESSION_TOUCHED)
    {
        lv_obj_set_size(left_eye, EYE_WIDTH, 75);
        lv_obj_set_pos(left_eye, LEFT_EYE_X, 82);
        lv_obj_set_size(right_eye, EYE_WIDTH, 75);
        lv_obj_set_pos(right_eye, RIGHT_EYE_X, 82);
        lv_obj_set_size(mouth, 50, 32);
    }
    else
    {
        lv_obj_set_size(left_eye, EYE_WIDTH, EYE_HEIGHT);
        lv_obj_set_pos(left_eye, LEFT_EYE_X, 75);
        lv_obj_set_size(right_eye, EYE_WIDTH, EYE_HEIGHT);
        lv_obj_set_pos(right_eye, RIGHT_EYE_X, 75);
        lv_obj_set_size(mouth, 45, 30);
    }
}

/** @brief Face_PlayAnimation : Starts a non-blocking face animation. */
void Face_PlayAnimation(FaceAnimation animation)
{
    active_animation = animation;
    animation_start_time = k_uptime_get();
}

static void Face_UpdateBlink(void)
{
    int64_t elapsed = k_uptime_get() - animation_start_time;
    int height;

    if (elapsed < 100)
    {
        height = EYE_HEIGHT -
                 ((EYE_HEIGHT - EYE_MIN_HEIGHT) * (int)elapsed / 100);
    }
    else if (elapsed < 200)
    {
        height = EYE_MIN_HEIGHT +
                 ((EYE_HEIGHT - EYE_MIN_HEIGHT) * ((int)elapsed - 100) / 100);
    }
    else
    {
        animation_start_time = k_uptime_get();
        height = EYE_HEIGHT;
    }

    lv_obj_set_size(left_eye, EYE_WIDTH, height);
    lv_obj_set_pos(left_eye, LEFT_EYE_X, EYE_CENTER_Y - (height / 2));
}

/** @brief Face_Update : Advances the active animation state. */
void Face_Update(void)
{
    if (active_animation == FACE_ANIMATION_BLINK)
    {
        Face_UpdateBlink();
    }
}
