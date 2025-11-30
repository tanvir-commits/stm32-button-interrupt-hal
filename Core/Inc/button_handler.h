/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    button_handler.h
  * @brief   Button handler module - simple button debouncing and event detection
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef BUTTON_HANDLER_H
#define BUTTON_HANDLER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported types ------------------------------------------------------------*/
typedef enum {
    BUTTON_ID_UP,      // A0 (PA0)
    BUTTON_ID_DOWN,    // A1 (PA1)
    BUTTON_ID_COUNT
} ButtonId_t;

/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions prototypes ---------------------------------------------*/
void ButtonHandler_Init(void);
void ButtonHandler_Process(void);
void ButtonHandler_OnInterrupt(uint16_t GPIO_Pin);

#ifdef __cplusplus
}
#endif

#endif /* BUTTON_HANDLER_H */

