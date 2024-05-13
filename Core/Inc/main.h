/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "stm32f3xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include  "Debug.h"
#include  "arm_itm.h"    
#include  <math.h>
#include  "arm_math.h"
#include  "FifoBuf.h"    //
#include  "Regulator.h"  
  
#define  DEBUG_ITM  
  
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern uint8_t              bADC_Cmplete ;
extern HRTIM_HandleTypeDef  hhrtim1;
extern TIM_HandleTypeDef    htim3;

extern UART_HandleTypeDef * pMBuart;
extern TIM_HandleTypeDef  * pMBTim;
extern TIM_HandleTypeDef  * pSlopeTim;
//extern COMP_HandleTypeDef * pCompCur1;
//extern COMP_HandleTypeDef * pCompCur2;
extern HRTIM_HandleTypeDef* pHrtim;
extern DAC_HandleTypeDef hdac1;
extern DAC_HandleTypeDef hdac2;
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
void Init(void);
void  HRTIM1_Init();
void Init_dac(void);
/* USER CODE END EM */

void HAL_HRTIM_MspPostInit(HRTIM_HandleTypeDef *hhrtim);

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MB_TIM_PERIOD_ARR 50
#define DAC_BUFF_SIZE 64
#define MB_BUAD_RATE 57600
#define TIM_PERIOD_M 6000
#define TIM_PERIOD_B 12000
#define Addr_0_Pin GPIO_PIN_13
#define Addr_0_GPIO_Port GPIOC
#define Addr_1_Pin GPIO_PIN_14
#define Addr_1_GPIO_Port GPIOC
#define Addr_2_Pin GPIO_PIN_15
#define Addr_2_GPIO_Port GPIOC
#define ZUM_Pin GPIO_PIN_2
#define ZUM_GPIO_Port GPIOC
#define DIR_RS_Pin GPIO_PIN_3
#define DIR_RS_GPIO_Port GPIOC
#define KYE_MAN_AVT_Pin GPIO_PIN_1
#define KYE_MAN_AVT_GPIO_Port GPIOA
#define KYE_FIX_UST_Pin GPIO_PIN_4
#define KYE_FIX_UST_GPIO_Port GPIOC
#define KYE_OFF_Pin GPIO_PIN_0
#define KYE_OFF_GPIO_Port GPIOB
#define DRV2_FLT3_Pin GPIO_PIN_10
#define DRV2_FLT3_GPIO_Port GPIOB
#define Test_Toggle0_Pin GPIO_PIN_12
#define Test_Toggle0_GPIO_Port GPIOB
#define Test_Toggle1_Pin GPIO_PIN_13
#define Test_Toggle1_GPIO_Port GPIOB
#define Test_Toggle2_Pin GPIO_PIN_14
#define Test_Toggle2_GPIO_Port GPIOB
#define Test_Toggle_Pin GPIO_PIN_15
#define Test_Toggle_GPIO_Port GPIOB
#define DRV1_FLT2_Pin GPIO_PIN_15
#define DRV1_FLT2_GPIO_Port GPIOA
#define LED2_Pin GPIO_PIN_12
#define LED2_GPIO_Port GPIOC
#define InPhaseFailure_Pin GPIO_PIN_3
#define InPhaseFailure_GPIO_Port GPIOB
#define OverHeatEEV7_Pin GPIO_PIN_4
#define OverHeatEEV7_GPIO_Port GPIOB
#define OUTCOMP_CHB2_Pin GPIO_PIN_5
#define OUTCOMP_CHB2_GPIO_Port GPIOB
#define OUTCOMP_CHB2_EXTI_IRQn EXTI9_5_IRQn
#define OUTCOMP_CHB1_Pin GPIO_PIN_6
#define OUTCOMP_CHB1_GPIO_Port GPIOB
#define OUTCOMP_CHB1_EXTI_IRQn EXTI9_5_IRQn
#define Input_Tst_Pin GPIO_PIN_8
#define Input_Tst_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
