/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Shoot_Water_Pin GPIO_PIN_15
#define Shoot_Water_GPIO_Port GPIOC
#define ADC1_4S_Pin GPIO_PIN_0
#define ADC1_4S_GPIO_Port GPIOA
#define mosfetPin_Pin GPIO_PIN_1
#define mosfetPin_GPIO_Port GPIOA
#define ADC1_6S_Pin GPIO_PIN_2
#define ADC1_6S_GPIO_Port GPIOA
#define RESET_SPI_Pin GPIO_PIN_3
#define RESET_SPI_GPIO_Port GPIOA
#define NSS_SPI_Pin GPIO_PIN_4
#define NSS_SPI_GPIO_Port GPIOA
#define DIO0_SPI_Pin GPIO_PIN_0
#define DIO0_SPI_GPIO_Port GPIOB
#define emergencyButton_Pin GPIO_PIN_2
#define emergencyButton_GPIO_Port GPIOB
#define emergencyButton_EXTI_IRQn EXTI2_IRQn
#define ToArduino_TX_Pin GPIO_PIN_6
#define ToArduino_TX_GPIO_Port GPIOB
#define Dir_pin_Pin GPIO_PIN_8
#define Dir_pin_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
typedef struct {
    uint8_t boat_state;
    float VBat_4s;
    float VBat_6s;
    int shoot_duration;
    uint8_t shoot_state;
    int servo_1;
    int servo_2;
    int servo_3;
    uint8_t servo_state;
    int32_t stepper_steps;
    uint16_t stepper_speed;
    uint8_t stepper_run;
    uint8_t stepper_state;
} ASV_Info;

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
