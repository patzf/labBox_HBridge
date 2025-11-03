/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "shell.h"    // STM Shell
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void Start_PWM(void);
void Stop_PWM(void);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define EN_Q3_DRV_IN_Pin GPIO_PIN_0
#define EN_Q3_DRV_IN_GPIO_Port GPIOA
#define EN_Q4_DRV_IN_Pin GPIO_PIN_1
#define EN_Q4_DRV_IN_GPIO_Port GPIOA
#define EN_Q2_DRV_IN_Pin GPIO_PIN_5
#define EN_Q2_DRV_IN_GPIO_Port GPIOA
#define EN_Q1_DRV_IN_Pin GPIO_PIN_10
#define EN_Q1_DRV_IN_GPIO_Port GPIOA
#define T_SWDIO_Pin GPIO_PIN_13
#define T_SWDIO_GPIO_Port GPIOA
#define T_SWCLK_Pin GPIO_PIN_14
#define T_SWCLK_GPIO_Port GPIOA
#define LED_Pin GPIO_PIN_8
#define LED_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define FTIM_PSC_CK		170E6F
#define PSC				0
#define fPWM_TIM1		100E3
#define TPWM_TIM1		(1.0/fPWM_TIM1/2) //2 weil center aligned mode 1
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
