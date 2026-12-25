/****************************************************************************************************
*                                                                                                  *
* FILENAME : Touch.h                                                                               *
* DESCRIPTION : Interface for touch sensor control.                                                 *
*                                                                                                  *
* NOTES :                                                                                          *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#ifndef TOUCH_H
#define TOUCH_H

/**
 * @brief Touch_Init : Initializes the touch sensor GPIO.
 *
 * @return void
 */
void Touch_Init(void);

/**
 * @brief Touch_GetState : Reads the current touch sensor state.
 *
 * @return int : Current digital input state, or a negative error code.
 */
int Touch_GetState(void);

#endif /* TOUCH_H */
