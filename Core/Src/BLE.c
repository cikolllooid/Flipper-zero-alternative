#include "BLE.h"
#include "main.h"
#include "SDcard.h"

char *menuTitlesBle[3] = {"start attack", "timer", "Select File"};

int selectedFileBLE = 0;
int megaBLE = 0;
int timerInitBLE = 0;
char fileListBLE[MAX_FILES][MAX_FILENAME_LENGTH];
uint8_t fileCountBLE = 0;
int start_BLE = 0;
int menuBLEinit = 0;
int selectedTime = 200;
char attackBuffBLE[40];

void processFileREADMenuBLE() {
    if (!megaBLE) {
        currentMenu = MENU_SEL_FILE_BLE;
        file_read = 1;
        megaBLE = 1;
        displayFILEREADMenu("/BLE", fileListBLE, &fileCountBLE, selectedFileBLE);
        return;
    }

    const int maxVisibleItems = 3;

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFileBLE = (selectedFileBLE - 1 + fileCountBLE) % fileCountBLE;
		if (selectedFileBLE < scrollOffset) {
			scrollOffset = selectedFileBLE;
		}
		displayFILEREADMenu("/BLE", fileListBLE, &fileCountBLE, selectedFileBLE);
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFileBLE = (selectedFileBLE + 1) % fileCountBLE;
		if (selectedFileBLE >= scrollOffset + maxVisibleItems) {
			scrollOffset = selectedFileBLE - maxVisibleItems + 1;
		}
		displayFILEREADMenu("/BLE", fileListBLE, &fileCountBLE, selectedFileBLE);
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_BLE;
        scrollOffset = 0;
        megaBLE = 0;
        file_read = 0;
        displayMENU(menuTitlesBle, 3);
    }
}

void displayTimerBLE(){
	char timer[32];
	if(!timerInitBLE){
		snprintf(timer, sizeof(timer), "Selected time: %d", selectedTime);
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, timer);
		ssd1306_UpdateScreen();
		timerInitBLE = 1;
	}

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
		uint32_t start_time = HAL_GetTick();
		while (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
			uint32_t elapsed_time = (HAL_GetTick() - start_time) / 1000;

			if (elapsed_time >= 1) {
				HAL_Delay(150);
				selectedTime += 10;
			} else {
				HAL_Delay(150);
				selectedTime += 1;
			}

			snprintf(timer, sizeof(timer), "Selected time: %d", selectedTime);
			ssd1306_Fill(0);
			displayStringAtPos(0, 0, timer);
			ssd1306_UpdateScreen();
		}
	}

	else if(HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET){
		uint32_t start_time1 = HAL_GetTick();
		while (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
			uint32_t elapsed_time1 = (HAL_GetTick() - start_time1) / 1000;

			if (elapsed_time1 >= 1) {
				HAL_Delay(150);
				selectedTime -= 10;
			} else {
				HAL_Delay(150);
				selectedTime -= 1;
			}

			snprintf(timer, sizeof(timer), "Selected time: %d", selectedTime);
			ssd1306_Fill(0);
			displayStringAtPos(0, 0, timer);
			ssd1306_UpdateScreen();
		}
	}

	else if(HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		currentMenu = MENU_BLE;
		selectedItem = 0;
		timerInitBLE = 0;
		displayMENU(menuTitlesBle, 3);
		HAL_Delay(500);
	}
}

void execute_script_ble(int fileIndex) {
    FIL file;
    FRESULT res;
    char line[128];

    sd_cs_low();
    mount_fileSystem();

    if (fileIndex < 0 || fileIndex >= fileCountBLE) {
		printf("Invalid file index\n");
		HAL_UART_Transmit(&huart2, "Invalid file index\n", strlen("Invalid file index\n"), 1000);
		return;
	}

	char fileName[64];
	snprintf(fileName, sizeof(fileName), "/BLE/%s", fileListBLE[fileIndex]);

    res = f_open(&file, fileName, FA_READ);
    if (res != FR_OK) {
        printf("Не удалось открыть файл: %d\n", res);
        return;
    }

    snprintf(attackBuffBLE, sizeof(attackBuffBLE), "BLE time: %d\n", selectedTime);
	HAL_UART_Transmit(&huart2, (uint8_t *)attackBuffBLE, strlen(attackBuffBLE), 1000);
	HAL_Delay(200);
	memset(attackBuffBLE, 0, sizeof(attackBuffBLE));

    while (f_gets(line, sizeof(line), &file)) {
    	HAL_UART_Transmit(&huart2, (uint8_t *)line, strlen(line), 100);
    	HAL_Delay(200);
    }


    f_close(&file);
    sd_cs_high();
}


void displayBleMenu() {
    ssd1306_Fill(0);
    displayStringAtPos(0, 0, "BLE Attack");
    displayStringAtPos(0, 15, "1. Start Attack");
    ssd1306_UpdateScreen();

    if (start_BLE == 1) {
    	execute_script_ble(selectedFileBLE);
		start_BLE = 0;
	}

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_BLE;
        displayMENU(menuTitlesBle, 3);
    }
}

void processBLEMenu() {
    if (!menuBLEinit) {
        currentMenu = MENU_BLE;
        displayMENU(menuTitlesBle, 3);
        menuBLEinit = 1;
        return;
    }

    const int totalItems = 3;
    const int maxVisibleItems = 3;

    // Кнопка "Вверх"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        selectedItem = (selectedItem - 1 + totalItems) % totalItems; // Перемещение вверх
        if (selectedItem < scrollOffset) {
            scrollOffset = selectedItem; // Прокрутка вверх
        }
        displayMENU(menuTitlesBle, 3);
        HAL_Delay(150);
    }

    // Кнопка "Вниз"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        selectedItem = (selectedItem + 1) % totalItems; // Перемещение вниз
        if (selectedItem >= scrollOffset + maxVisibleItems) {
            scrollOffset = selectedItem - maxVisibleItems + 1; // Прокрутка вниз
        }
        displayMENU(menuTitlesBle, 3);
        HAL_Delay(150);
    }

    // Кнопка "Выбор"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        switch (selectedItem) {
            case 0:
                currentMenu = MENU_BLE_START;
                start_BLE = 1;
                selectedItem = 0;
                break;
            case 1:
                currentMenu = MENU_TIMER_BLE;
                selectedItem = 0;
                break;
            case 2:
            	currentMenu = MENU_SEL_FILE_BLE;
            	selectedItem = 0;
            	break;
        }
        selectedItem = 0;
        scrollOffset = 0; // Сброс прокрутки
    }

    // Кнопка "Назад"
    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_MAIN;
        selectedItem = 0;
        scrollOffset = 0;
        menuBLEinit = 0; // Сброс прокрутки
        displayMainMenu();
    }
}
