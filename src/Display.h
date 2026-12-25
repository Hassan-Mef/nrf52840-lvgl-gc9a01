/****************************************************************************************************
*                                                                                                  *
* FILENAME : Display.h                                                                             *
* DESCRIPTION : Interface for GC9A01 TFT display control.                                           *
*                                                                                                  *
* NOTES :                                                                                          *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#ifndef DISPLAY_H
#define DISPLAY_H

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Display_Init : Initializes the GC9A01 TFT display.
 *
 * @return void
 */
void Display_Init(void);

/**
 * @brief Display_SetWindow : Sets the active display drawing window.
 *
 * @param x_start : Starting X coordinate.
 * @param y_start : Starting Y coordinate.
 * @param x_end : Ending X coordinate.
 * @param y_end : Ending Y coordinate.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_SetWindow(uint16_t x_start, uint16_t y_start,
                      uint16_t x_end, uint16_t y_end);

/**
 * @brief Display_StartPixelWrite : Starts writing pixel data to the display.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_StartPixelWrite(void);

/**
 * @brief Display_WritePixels : Writes a pixel buffer to the display.
 *
 * @param pixels : Pointer to pixel data.
 * @param len : Number of bytes to write.
 *
 * @return 0 on success, negative error code on failure.
 */
int Display_WritePixels(const uint8_t *pixels, size_t len);

#endif /* DISPLAY_H */
