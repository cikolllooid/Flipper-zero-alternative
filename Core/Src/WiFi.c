#include "WiFi.h"
#include "main.h"

int start_hand = 0;
int selectedId = 0;
int start_scan = 0;
int selectedTimeWIFI = 30;
char attackBuffWIFI[128];
int menuInitializedWIFI = 0;

char* menuTitlesWIFI[5] = {"Scan", "Select ap", "Timer", "Handshake", "Deauth"};

void displaySpamMenu(){
	ssd1306_Fill(0);
	displayStringAtPos(0, 0, "Handshake Attack");
	displayStringAtPos(0, 15, "1. Start Attack");
	ssd1306_UpdateScreen();


	if(start_hand == 1){
		snprintf(attackBuffWIFI, sizeof(attackBuffWIFI), "Handshake id: %d, time: %d", selectedId, selectedTimeWIFI);
		HAL_UART_Transmit(&huart2, (uint8_t *)attackBuffWIFI, strlen(attackBuffWIFI), 1000);
		start_hand = 0;
	}

	if(HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET){
		HAL_Delay(200);  // Задержка для предотвращения дребезга
		currentMenu = MENU_WIFI_ATTACK;
		memset(attackBuffWIFI, 0, 50);
		displayMENU(menuTitlesWIFI, 5);
	}
}

void displayScanMenu() {
    static uint8_t wifimenuInitializedWIFI = 0;
    static uint8_t scanningInProgress = 0;
    static uint32_t scanStartTime = 0;

    if (!wifimenuInitializedWIFI) {
        ssd1306_Fill(0);
        displayStringAtPos(0, 0, "Wifi Menu");
        ssd1306_SetCursor(0, 15);
        ssd1306_WriteString("Press OK to scan", Font_7x10, White);
        ssd1306_UpdateScreen();
        wifimenuInitializedWIFI = 1;
        scanningInProgress = 0; // Сброс состояния сканирования
    }

    // Начало сканирования
    if (start_scan == 1 && !scanningInProgress) {
        if (HAL_UART_Transmit(&huart2, (uint8_t *)"Scan\n", 5, 1000) == HAL_OK) {
            scanningInProgress = 1;
            scanStartTime = HAL_GetTick(); // Фиксация времени начала сканирования
            ssd1306_SetCursor(0, 30);
            ssd1306_WriteString("Scanning...", Font_7x10, White);
            ssd1306_UpdateScreen();
        } else {
            ssd1306_SetCursor(0, 30);
            ssd1306_WriteString("Error starting scan", Font_7x10, White);
            ssd1306_UpdateScreen();
        }
        start_scan = 0;
    }

    if (scanningInProgress && received == 1) {
        ssd1306_Fill(0);
        HAL_Delay(100);
        char *line = strtok((char *)rxBuffer, "\n");
        uint8_t row = 0;

        while (line != NULL && row < max_line) {
            char numberedLine[32];
            snprintf(numberedLine, sizeof(numberedLine), "%d: %s", row, line);

            ssd1306_SetCursor(0, row * 10);
            ssd1306_WriteString(numberedLine, Font_7x10, White);

            line = strtok(NULL, "\n");
            row++;
        }
        ssd1306_UpdateScreen();

        memset(rxBuffer, 0, RX_BUFFER_SIZE);
        received = 0;
        scanningInProgress = 0;
    }

    if (scanningInProgress && (HAL_GetTick() - scanStartTime > 5000)) {
        ssd1306_Fill(0);
        ssd1306_SetCursor(0, 30);
        ssd1306_WriteString("Scan timeout", Font_7x10, White);
        ssd1306_UpdateScreen();
        scanningInProgress = 0; // Сброс состояния сканирования
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_WIFI_ATTACK;
        displayMENU(menuTitlesWIFI, 5);
        wifimenuInitializedWIFI = 0; // Сброс инициализации при выходе
    }
}

void displaydeauth() {
	static uint8_t deauthInitialized = 0;
	if (!deauthInitialized) {
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, "Deauth Menu");
		ssd1306_SetCursor(0, 15);
		ssd1306_WriteString("Press OK to scan", Font_7x10, White);
		ssd1306_UpdateScreen();
		deauthInitialized = 1;
	}

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET && selectedTimeWIFI != 0 && selectedTimeWIFI <= 255) {
		HAL_Delay(200);
		snprintf(attackBuffWIFI, sizeof(attackBuffWIFI), "Deauth id: %d, time: %d", selectedId, selectedTimeWIFI);

		if (HAL_UART_Transmit(&huart2, (uint8_t *)attackBuffWIFI, strlen(attackBuffWIFI), 1000) == HAL_OK) {
			ssd1306_Fill(0);
			ssd1306_SetCursor(0, 0);
			ssd1306_WriteString("Attack started", Font_7x10, White);
			ssd1306_UpdateScreen();
			HAL_Delay(300);
		} else {
			ssd1306_Fill(0);
			ssd1306_SetCursor(0, 0);
			ssd1306_WriteString("UART Error", Font_7x10, White);
			ssd1306_UpdateScreen();
			HAL_Delay(300);
		}
	}

	if(HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET){
		HAL_Delay(200);
		currentMenu = MENU_WIFI_ATTACK;
		displayMENU(menuTitlesWIFI, 5);
		deauthInitialized = 0;
		memset(attackBuffWIFI, 0, 50);
	}
}

static uint8_t timerInit = 0;

void displayTimer(){
	char timer[32];
	if(!timerInit){
		snprintf(timer, sizeof(timer), "Selected time: %d", selectedTimeWIFI);
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, timer);
		ssd1306_UpdateScreen();
		timerInit = 1;
	}

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
		uint32_t start_time = HAL_GetTick();
		while (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
			uint32_t elapsed_time = (HAL_GetTick() - start_time) / 1000;

			if (elapsed_time >= 1) {
				HAL_Delay(150);
				selectedTimeWIFI += 10;
			} else {
				HAL_Delay(150);
				selectedTimeWIFI += 1;
			}

			snprintf(timer, sizeof(timer), "Selected time: %d", selectedTimeWIFI);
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
				selectedTimeWIFI -= 10;
			} else {
				HAL_Delay(150);
				selectedTimeWIFI -= 1;
			}

			snprintf(timer, sizeof(timer), "Selected time: %d", selectedTimeWIFI);
			ssd1306_Fill(0);
			displayStringAtPos(0, 0, timer);
			ssd1306_UpdateScreen();
		}
	}

	else if(HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		currentMenu = MENU_WIFI_ATTACK;
		selectedItem = 0;
		timerInit = 0;
		displayMENU(menuTitlesWIFI, 5);
		HAL_Delay(500);
	}

}

void displaySelectAPS(){
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "Selected ID: %d", selectedId);
    ssd1306_Fill(0);
    displayStringAtPos(0, 0, buffer);
    ssd1306_UpdateScreen();

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
		HAL_Delay(150);
		selectedId = selectedId + 1;
		snprintf(buffer, sizeof(buffer), "Selected ID: %d", selectedId);
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, buffer);
		ssd1306_UpdateScreen();
	}

	else if(HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET){
		HAL_Delay(150);
		selectedId = selectedId - 1;
		snprintf(buffer, sizeof(buffer), "Selected ID: %d", selectedId);
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, buffer);
		ssd1306_UpdateScreen();
	}

	else if(HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		currentMenu = MENU_WIFI_ATTACK;
		selectedItem = 0;
		displayMENU(menuTitlesWIFI, 5);
		HAL_Delay(500);
	}
}

void processButtonsWIFIMenu() {
    if (!menuInitializedWIFI) {
        currentMenu = MENU_WIFI_ATTACK;
        displayMENU(menuTitlesWIFI, 5);
        menuInitializedWIFI = 1;
        return;
    }

    const int totalItems = 5;
    const int maxVisibleItems = 3;

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        selectedItem = (selectedItem - 1 + totalItems) % totalItems; // Перемещение вверх
        if (selectedItem < scrollOffset) {
            scrollOffset = selectedItem; // Прокрутка вверх
        }
        displayMENU(menuTitlesWIFI, 5);
        HAL_Delay(150);
    }

    // Кнопка "Вниз"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        selectedItem = (selectedItem + 1) % totalItems; // Перемещение вниз
        if (selectedItem >= scrollOffset + maxVisibleItems) {
            scrollOffset = selectedItem - maxVisibleItems + 1; // Прокрутка вниз
        }
        displayMENU(menuTitlesWIFI, 5);
        HAL_Delay(150);
    }

    // Кнопка "Выбор"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        switch (selectedItem) {
			case 0:
				currentMenu = MENU_SCAN;
				start_scan = 1;
				selectedItem = 0;
				break;
            case 1:
                currentMenu = MENU_SELECT_AP;
                selectedItem = 0;
                break;
            case 2:
                currentMenu = MENU_TIMER;
                selectedItem = 0;
                break;
            case 3:
                currentMenu = MENU_SPAM;
                selectedItem = 0;
                start_hand = 1;
                break;
            case 4:
                currentMenu = MENU_ATTACK;
                selectedItem = 0;
                break;
        }
        selectedItem = 0;
        scrollOffset = 0; // Сброс прокрутк
    }

    // Кнопка "Назад"
    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_MAIN;
        selectedItem = 0;
        scrollOffset = 0;
        menuInitializedWIFI = 0;// Сброс прокрутки
        displayMainMenu();
    }
}
