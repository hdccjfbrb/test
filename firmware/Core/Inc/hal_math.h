/**
 ******************************************************************************
 * @file    Core/Inc/hal_math.h
 * @brief   Freestanding <math.h> replacement for the ST HAL.
 *
 * The ST HAL includes <math.h> unconditionally (stm32h7xx_hal_def.h). The
 * firmware is built without a C library, therefore this header provides the
 * handful of declarations the HAL and LVGL use. `math.h` on the include path
 * simply includes this file (see Core/Inc/math.h).
 ******************************************************************************
 */

#ifndef HAL_MATH_H
#define HAL_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef float float_t;
typedef double double_t;

#define M_PI        3.14159265358979323846
#define M_PI_2      1.57079632679489661923
#define HUGE_VALF   (__builtin_huge_valf())
#define HUGE_VAL    (__builtin_huge_val())
#define NAN         (__builtin_nanf(""))

float  sqrtf(float x);
double sqrt(double x);
float  fabsf(float x);
double fabs(double x);

#ifdef __cplusplus
}
#endif

#endif /* HAL_MATH_H */
