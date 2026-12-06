/**
 ******************************************************************************
 * @file    Core/Inc/stm32h7xx_hal_conf.h
 * @brief   HAL configuration for the WeAct MiniSTM32H7xx demo firmware.
 *
 * Only the modules used by the board support package / LVGL port are
 * enabled. This keeps the image small and the build fast.
 ******************************************************************************
 */

#ifndef STM32H7xx_HAL_CONF_H
#define STM32H7xx_HAL_CONF_H

#ifdef __cplusplus
extern "C" {
#endif

/* ########################## Module Selection ############################## */
#define HAL_MODULE_ENABLED
#define HAL_CORTEX_MODULE_ENABLED
#define HAL_DMA_MODULE_ENABLED
#define HAL_EXTI_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_PWR_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED
#define HAL_FLASH_MODULE_ENABLED
#define HAL_SPI_MODULE_ENABLED
#define HAL_TIM_MODULE_ENABLED

/* ########################## Oscillator Values adaptation ################## */
#if !defined(HSE_VALUE)
#define HSE_VALUE               (25000000UL) /*!< WeAct H7 board: 25 MHz crystal */
#endif

#if !defined(HSE_STARTUP_TIMEOUT)
#define HSE_STARTUP_TIMEOUT     (100UL)      /*!< 100 ms */
#endif

#if !defined(HSI_VALUE)
#define HSI_VALUE               (64000000UL) /*!< Value of the Internal oscillator in Hz */
#endif

#if !defined(CSI_VALUE)
#define CSI_VALUE               (4000000UL)
#endif

#if !defined(LSI_VALUE)
#define LSI_VALUE               (32000UL)
#endif

#if !defined(LSE_VALUE)
#define LSE_VALUE               (32768UL)
#endif

#if !defined(LSE_STARTUP_TIMEOUT)
#define LSE_STARTUP_TIMEOUT     (5000UL)
#endif

#if !defined(EXTERNAL_CLOCK_VALUE)
#define EXTERNAL_CLOCK_VALUE    (12288000UL) /*!< Value of the external clock in Hz */
#endif

/* ########################### System Configuration ######################### */
#define  VDD_VALUE                     (3300UL)
#define  TICK_INT_PRIORITY             (15UL)      /*!< SysTick lowest priority */
#define  USE_RTOS                      0U
#define  USE_SD_TRANSCEIVER            0U
#define  USE_SPI_CRC                   0U
#define  USE_HAL_SPI_REGISTER_CALLBACKS 0U
#define  USE_HAL_TIM_REGISTER_CALLBACKS 0U

/* ########################## Assert Selection ############################## */
/* #define USE_FULL_ASSERT    1U */

/* ################## SPI peripheral configuration ########################## */
#define USE_SPI_CRC                     0U

/* Includes ---------------------------------------------------------------- */
#ifdef HAL_RCC_MODULE_ENABLED
#include "stm32h7xx_hal_rcc.h"
#endif

#ifdef HAL_GPIO_MODULE_ENABLED
#include "stm32h7xx_hal_gpio.h"
#endif

#ifdef HAL_EXTI_MODULE_ENABLED
#include "stm32h7xx_hal_exti.h"
#endif

#ifdef HAL_DMA_MODULE_ENABLED
#include "stm32h7xx_hal_dma.h"
#endif

#ifdef HAL_CORTEX_MODULE_ENABLED
#include "stm32h7xx_hal_cortex.h"
#endif

#ifdef HAL_FLASH_MODULE_ENABLED
#include "stm32h7xx_hal_flash.h"
#endif

#ifdef HAL_SPI_MODULE_ENABLED
#include "stm32h7xx_hal_spi.h"
#endif

#ifdef HAL_TIM_MODULE_ENABLED
#include "stm32h7xx_hal_tim.h"
#endif

#ifdef HAL_PWR_MODULE_ENABLED
#include "stm32h7xx_hal_pwr.h"
#endif

/* ########################## Assert Selection ############################## */
#ifdef USE_FULL_ASSERT
#define assert_param(expr) ((expr) ? (void)0U : assert_failed((uint8_t *)__FILE__, __LINE__))
void assert_failed(uint8_t *file, uint32_t line);
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */

#ifdef __cplusplus
}
#endif

#endif /* STM32H7xx_HAL_CONF_H */
