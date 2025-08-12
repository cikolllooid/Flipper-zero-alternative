/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "IRfile.h"
#include "USB.h"
#include "WiFi.h"
#include "BLE.h"
#include "fatfs.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c2;

SPI_HandleTypeDef hspi2;

TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
void myprintf(const char *fmt, ...);
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C2_Init(void);
static void MX_TIM4_Init(void);
static void MX_SPI2_Init(void);
/* USER CODE BEGIN PFP */

//--------------------------------OLED---------------------------------------------------
#define BIN_BUFFER_SIZE 1024
uint8_t rxBuffer[RX_BUFFER_SIZE];
uint8_t rxData;
uint8_t binBuffer[BIN_BUFFER_SIZE];

uint16_t rxIndex = 0;
uint8_t received = 0;
int8_t data_phase = 0;
uint16_t expected_size = 0;
uint16_t received_size = 0;
int max_line = 0;
int file_read = 0;
int selectedItem = 0;
const int iconSize = 16;
const int iconTextSpacing = 6;
const int backgroundWidth = 123;
const int backgroundHeight = 21;
const int spacingBetweenItems = 6;
const int firstItemOffset = 0;
const int maxVisibleItems = 3;
const int totalItems = 5;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance != USART2) return;

    if (data_phase == 0) {
        if (rxData == '\v') {
            rxBuffer[rxIndex] = '\0';

            if (strncmp((char*)rxBuffer, "Hand", 4) == 0) {
                data_phase = 1;
                rxIndex = 0;
                HAL_UART_Transmit(&huart2, "Nigga", 5, 1000);
            } else {
                rxIndex = 0;
                received = 1;
                max_line++;
                HAL_UART_Transmit(&huart2, rxBuffer, strlen((char*)rxBuffer), 1000);
            }
        } else if (rxIndex < RX_BUFFER_SIZE - 1) {
            rxBuffer[rxIndex++] = rxData;
            max_line++;
        }

    } else if (data_phase == 1) {
    	if (rxIndex == 0)
    	    expected_size = rxData;                    // младший байт
    	else
    	    expected_size |= ((uint16_t)rxData) << 8; // старший байт
    	rxIndex++;

        if (rxIndex >= 2) {
            rxIndex = 0;
            received_size = 0;  // Обязательно обнуляем!
            data_phase = 2;
            HAL_UART_Transmit(&huart2, "nigga2", 6, 1000);
        }
    } else if (data_phase == 2) {

    	if (received_size < expected_size && received_size < BIN_BUFFER_SIZE) {
    	    binBuffer[received_size++] = rxData;
    	    char dbg[32];
    	    sprintf(dbg, "rec:%d exp:%d\r\n", received_size, expected_size);
    	    HAL_UART_Transmit(&huart2, (uint8_t*)dbg, strlen(dbg), 1000);

    	}

    	if (received_size == expected_size) {
    	    HAL_UART_Transmit(&huart2, "nigga1", 6, 1000);
    	    process_data(binBuffer, expected_size);
    	    data_phase = 0;
    	    rxIndex = 0;
    	    received_size = 0;
    	}

    }

    HAL_UART_Receive_IT(&huart2, &rxData, 1);
}


MenuState currentMenu = MENU_MAIN;

uint8_t scrollOffset = 0;

void displayStringAtPos(uint8_t x, uint8_t y, const char *str) {
    ssd1306_SetCursor(x, y);
    ssd1306_WriteString(str, Font_7x10, White);
}

void displayFILEREADMenu(char *arg, char fileList[MAX_FILES][MAX_FILENAME_LENGTH], uint8_t *fileCount, int selectedFile) {
	if(file_read == 1){
		files_read(arg, fileList, fileCount);
	}
    ssd1306_Fill(0);

    if (selectedFile < scrollOffset) {
		scrollOffset = selectedFile;
	} else if (selectedFile >= scrollOffset + maxVisibleItems) {
		scrollOffset = selectedFile - maxVisibleItems + 1;
	}

	for (uint8_t i = 0; i < maxVisibleItems; i++) {
		int currentIndex = scrollOffset + i;
		if (currentIndex >= fileCount) break;

		int yPos = (i == 0)
					   ? firstItemOffset
					   : firstItemOffset + i * (iconSize + spacingBetweenItems);

		if (currentIndex == selectedFile) {
			ssd1306_DrawBitmap(1, yPos, epd_bitmap__item_sel_background, backgroundWidth, backgroundHeight, White);
		}

		displayStringAtPos(2 + iconSize + iconTextSpacing, yPos + (iconSize / 4), fileList[currentIndex]);
	}

    ssd1306_UpdateScreen();
}

void displayMENU(char **menuTitles, int total_items){
	ssd1306_Fill(0); // Очистка экрана

	if (selectedItem < scrollOffset) {
		scrollOffset = selectedItem;
	} else if (selectedItem >= scrollOffset + maxVisibleItems) {
		scrollOffset = selectedItem - maxVisibleItems + 1;
	}

	for (uint8_t i = 0; i < maxVisibleItems; i++) {
		int currentIndex = scrollOffset + i;
		if (currentIndex >= total_items) break;

		int yPos = (i == 0)
					   ? firstItemOffset
					   : firstItemOffset + i * (iconSize + spacingBetweenItems);

		if (currentIndex == selectedItem) {
			ssd1306_DrawBitmap(1, yPos, epd_bitmap__item_sel_background, backgroundWidth, backgroundHeight, White);
		}

		displayStringAtPos(2 + iconSize + iconTextSpacing, yPos + (iconSize / 4), menuTitles[currentIndex]);
	}

	ssd1306_UpdateScreen();
}

void displayMainMenu() {
    ssd1306_Fill(0);

    const int totalItems = 4;
    const int maxVisibleItems = 3;

    const char* menuTitles[4] = { "USB Attack", "WiFi Attack", "Infrared", "BLE" };
    const unsigned char* menuIcons[4] = { epd_bitmap_allArray[3], epd_bitmap_allArray[4], epd_bitmap_allArray[0], epd_bitmap_allArray[5] };

    if (selectedItem < scrollOffset) {
        scrollOffset = selectedItem;
    } else if (selectedItem >= scrollOffset + maxVisibleItems) {
        scrollOffset = selectedItem - maxVisibleItems + 1;
    }

    for (uint8_t i = 0; i < maxVisibleItems; i++) {
        int currentIndex = scrollOffset + i;
        if (currentIndex >= totalItems) break;

        int yPos = (i == 0)
                       ? firstItemOffset
                       : firstItemOffset + i * (iconSize + spacingBetweenItems);

        if (currentIndex == selectedItem) {
            ssd1306_DrawBitmap(1, yPos, epd_bitmap__item_sel_background, backgroundWidth, backgroundHeight, White);
        }

        ssd1306_DrawBitmap(4, yPos + 2, menuIcons[currentIndex], iconSize, iconSize, White);
        displayStringAtPos(2 + iconSize + iconTextSpacing, yPos + (iconSize / 4), menuTitles[currentIndex]);
    }

    ssd1306_UpdateScreen();
}

void processButtonsMain() {
	const int totalItems = 4;
	const int maxVisibleItems = 3;

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) { // Вверх
        HAL_Delay(100);
        selectedItem = (selectedItem - 1 + totalItems) % totalItems;
        if (selectedItem < scrollOffset) {
			scrollOffset = selectedItem;
		}
        displayMainMenu();
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) { // Вниз
        HAL_Delay(100);
        selectedItem = (selectedItem + 1) % totalItems;
        if (selectedItem >= scrollOffset + maxVisibleItems) {
            scrollOffset = selectedItem - maxVisibleItems + 1;
        }
        displayMainMenu();
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) { // Выбор
        HAL_Delay(100);
        if (currentMenu == MENU_MAIN) {
            if (selectedItem == 0) {
                currentMenu = MENU_USB_MAIN;
                selectedItem = 0;
            } else if (selectedItem == 1) {
                selectedItem = 0;
                currentMenu = MENU_WIFI_ATTACK;
            }else if (selectedItem == 2) {
                currentMenu = MENU_IR;
                selectedItem = 0;
            }else if (selectedItem == 3) {
                currentMenu = MENU_BLE;
                selectedItem = 0;
            }
        }
		scrollOffset = 0;
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_MAIN;
        scrollOffset = 0;
        selectedItem = 0;
        displayMainMenu();
    }
}

void processMenus(){
	switch (currentMenu) {
		case MENU_MAIN:
			processButtonsMain();
			break;
		case MENU_USB_MAIN:
			processUSBMEnu();
			break;
		case MENU_USB_ATTACK:
			displayUSBMenu();
			break;
		case MENU_SEL_FILE_USB:
			processFileREADMenuUSB();
			break;
		case MENU_WIFI_ATTACK:
			processButtonsWIFIMenu();
			break;
		case MENU_SELECT_AP:
			displaySelectAPS();
			break;
		case MENU_ATTACK:
			displaydeauth();
			break;
		case MENU_TIMER:
			displayTimer();
			break;
		case MENU_SPAM:
			displaySpamMenu();
			break;
		case MENU_SCAN:
			displayScanMenu();
			break;
		case MENU_IR:
			processIRMEnu();
			break;
		case MENU_TRANSIEVER:
			IRTrans();
			break;
		case MENU_RECEIVER:
			IRRead();
			break;
		case MENU_BLE:
			processBLEMenu();
			break;
		case MENU_BLE_START:
			displayBleMenu();
			break;
		case MENU_SEL_FILE_BLE:
			processFileREADMenuBLE();
			break;
		case MENU_TIMER_BLE:
			displayTimerBLE();
			break;
		case MENU_FILE_IR_SAVE:
			processButtonsIRFILE();
			break;
		case MENU_FILE_SELECT:
			processFileREADMenu();
			break;
		default:
			break;
	}
}

//----------------------------------------------------------OLED_END---------------------------------

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USB_DEVICE_Init();
  MX_USART2_UART_Init();
  MX_I2C2_Init();
  MX_TIM4_Init();
  MX_FATFS_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */
  ssd1306_Init();
    /* USER CODE BEGIN 2 */
  HAL_Delay(100);

  DWT_Init(); // счётчик для микросекундных пауз
  FRESULT res;
  sd_cs_low();
  res = check_and_mount_filesystem();
  if (res != FR_OK) {
	  printf("Filesystem mount failed.\n");
  }

  unmount_fileSystem();
	sd_cs_high();
    //some variables for FatFs
    //Result after operations
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  my_enableIRIn();
  /* USER CODE BEGIN WHILE */
  displayMainMenu();
  while (1)
  	{

	  processMenus();
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 13;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 0;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 0;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */
  HAL_TIM_MspPostInit(&htim4);

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */
  HAL_UART_Receive_IT(&huart2, &rxData, 1);
  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(boardLED_GPIO_Port, boardLED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : boardLED_Pin */
  GPIO_InitStruct.Pin = boardLED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(boardLED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PA5 PA6 PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB1 recive_IR_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_1|recive_IR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : CS_Pin */
  GPIO_InitStruct.Pin = CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(CS_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
