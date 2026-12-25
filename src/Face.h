/****************************************************************************************************
*                                                                                                  *
* FILENAME : Face.h                                                                                *
* DESCRIPTION : Interface for bot face rendering and animation control.                            *
*                                                                                                  *
* NOTES :                                                                                          *
*                                                                                                  *
* AUTHOR : Hassan Mehmood                                                                          *
****************************************************************************************************/

#ifndef FACE_H
#define FACE_H

typedef enum
{
    FACE_EXPRESSION_NORMAL,
    FACE_EXPRESSION_TOUCHED
} FaceExpression;

typedef enum
{
    FACE_ANIMATION_NONE,
    FACE_ANIMATION_BLINK
} FaceAnimation;

/** @brief Face_Init : Creates the default bot face. */
void Face_Init(void);

/** @brief Face_SetExpression : Applies a static face expression. */
void Face_SetExpression(FaceExpression expression);

/** @brief Face_PlayAnimation : Starts a non-blocking face animation. */
void Face_PlayAnimation(FaceAnimation animation);

/** @brief Face_Update : Advances the active animation state. */
void Face_Update(void);

#endif /* FACE_H */
