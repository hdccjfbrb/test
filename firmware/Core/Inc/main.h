/**
 ******************************************************************************
 * @file    Core/Inc/main.h
 * @brief   Common includes and prototypes.
 ******************************************************************************
 */

#ifndef MAIN_H
#define MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

#include "stm32h7xx_hal.h"

/* --- clocks (clock.c) -------------------------------------------------- */
void     clock_init(void);
uint32_t clock_get_cpu_freq(void);

/* --- 1 ms tick (systick.c, overrides the weak CMSIS handler) ------------ */
void     systick_init(void);
uint32_t systick_get(void);
void     delay_ms(uint32_t ms);

/* --- peripherals -------------------------------------------------------- */
void     gpio_init(void);            /* LEDs, key                 (gpio.c)   */
void     spi4_init(void);            /* LCD SPI bus (10 MHz)      (spi.c)    */
void     tim1_pwm_init(void);        /* back light PWM            (tim.c)    */

void     error_handler(const char *file, int line);
#define  ERROR_HANDLER()  error_handler(__FILE__, __LINE__)

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
