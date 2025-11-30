/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    button_handler.c
  * @brief   Button handler implementation - assumes hardware debouncing
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "button_handler.h"
#include "main.h"
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private variables ---------------------------------------------------------*/
static uint32_t button_up_count = 0;    // Counter for UP button presses
static uint32_t button_down_count = 0;  // Counter for DOWN button presses

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize button handler
  * @retval None
  */
void ButtonHandler_Init(void)
{
  /* Initialize counters */
  button_up_count = 0;
  button_down_count = 0;
}

/**
  * @brief  Process button events (call in main loop)
  * @retval None
  */
void ButtonHandler_Process(void)
{
  /* Nothing to do - hardware handles debouncing */
}

/**
  * @brief  Handle button interrupt (call from ISR callback)
  * @param  GPIO_Pin: Pin that triggered the interrupt
  * @retval None
  */
void ButtonHandler_OnInterrupt(uint16_t GPIO_Pin)
{
  GPIO_PinState pin_state;
  
  if (GPIO_Pin == BUTTON_UP_Pin)
  {
    pin_state = HAL_GPIO_ReadPin(BUTTON_UP_GPIO_Port, BUTTON_UP_Pin);
    if (pin_state == GPIO_PIN_RESET)
    {
      button_up_count++;
      button_down_count = 0;
      printf("UP count=%lu\r\n", button_up_count);
    }
  }
  
  if (GPIO_Pin == BUTTON_DOWN_Pin)
  {
    pin_state = HAL_GPIO_ReadPin(BUTTON_DOWN_GPIO_Port, BUTTON_DOWN_Pin);
    if (pin_state == GPIO_PIN_RESET)
    {
      button_down_count++;
      button_up_count = 0;
      printf("DOWN count=%lu\r\n", button_down_count);
    }
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

