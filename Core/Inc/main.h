/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "stdbool.h"
#include "Icons.h"
#include "string.h"
#include "stdio.h"
#include <stdarg.h>

extern UART_HandleTypeDef huart2;

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
#define boardLED_Pin GPIO_PIN_13
#define boardLED_GPIO_Port GPIOC

#define CS_Pin GPIO_PIN_2
#define CS_GPIO_Port GPIOB

#define recive_IR_Pin GPIO_PIN_5
#define recive_IR_GPIO_Port GPIOB

typedef enum {
    MENU_MAIN,
    MENU_USB_ATTACK,
    MENU_SEL_FILE_USB,
    MENU_USB_MAIN,
    MENU_WIFI_ATTACK,
    MENU_SELECT_AP,
    MENU_SCAN,
    MENU_ATTACK,
    MENU_SPAM,
    MENU_TIMER,
    MENU_IR,
    MENU_RECEIVER,
    MENU_TRANSIEVER,
    MENU_BLE,
    MENU_SEL_FILE_BLE,
    MENU_BLE_START,
    MENU_TIMER_BLE,
    MENU_FILE_IR_SAVE,
    MENU_FILE_SELECT
} MenuState;

extern MenuState currentMenu;
extern uint8_t scrollOffset;
extern int file_read;


#define ROW_PIN     GPIO_PIN_7  // Вверх A7
#define ROW_PIN1    GPIO_PIN_6  // Выбор A6
#define ROW_PIN2    GPIO_PIN_5  // Вниз A5
#define ROW_PIN3    GPIO_PIN_1  // Вниз B1
#define RX_BUFFER_SIZE 1024
/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern uint8_t rxBuffer[RX_BUFFER_SIZE];
extern uint8_t received;

extern const unsigned char epd_bitmap__icon_ir[];
extern const unsigned char epd_bitmap__icon_usb[];
extern const unsigned char epd_bitmap__icon_wifi[];
extern const unsigned char epd_bitmap__ble_icon[];
extern const unsigned char epd_bitmap__item_sel_background[];
extern const unsigned char epd_bitmap__scrollbar_background[];
extern const unsigned char* epd_bitmap_allArray[6];

extern int max_line;
extern int selectedItem;
extern const int iconSize;
extern const int iconTextSpacing;
extern const int backgroundWidth;
extern const int backgroundHeight;
extern const int spacingBetweenItems;
extern const int firstItemOffset;
extern const int maxVisibleItems;
/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
#define MAX_FILES 50
#define MAX_FILENAME_LENGTH 32

void displayFILEREADMenu(char *arg, char fileList[MAX_FILES][MAX_FILENAME_LENGTH], uint8_t *fileCount, int selectedFile);
void displayMENU(char **menuTitles, int total_items);
void displayMainMenu();
void displayStringAtPos(uint8_t x, uint8_t y, const char *str);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define boardLED_Pin GPIO_PIN_13
#define boardLED_GPIO_Port GPIOC
#define CS_Pin GPIO_PIN_2
#define CS_GPIO_Port GPIOB
#define recive_IR_Pin GPIO_PIN_5
#define recive_IR_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define SD_SPI_HANDLE hspi2

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
