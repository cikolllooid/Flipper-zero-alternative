#include "USB.h"
#include "main.h"
#include "SDcard.h"
#include "keyboardik.h"

char fileListUSB[MAX_FILES][MAX_FILENAME_LENGTH];
uint8_t fileCountUSB = 0;
int usbInit = 0;
char *menuUsb[2] = {"Attack", "Select File"};
int selectedFileUSB = 0;
int menuInitializedUSB = 0;

void processFileREADMenuUSB() {
    if (!menuInitializedUSB) {
        currentMenu = MENU_SEL_FILE_USB;
        file_read = 1;
        menuInitializedUSB = 1;
        displayFILEREADMenu("/USB", fileListUSB, &fileCountUSB, selectedFileUSB);
        return;
    }

    const int maxVisibleItems = 3;

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFileUSB = (selectedFileUSB - 1 + fileCountUSB) % fileCountUSB;
		if (selectedFileUSB < scrollOffset) {
			scrollOffset = selectedFileUSB;
		}
		displayFILEREADMenu("/USB", fileListUSB, &fileCountUSB, selectedFileUSB);
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFileUSB = (selectedFileUSB + 1) % fileCountUSB;
		if (selectedFileUSB >= scrollOffset + maxVisibleItems) {
			scrollOffset = selectedFileUSB - maxVisibleItems + 1;
		}
		displayFILEREADMenu("/USB", fileListUSB, &fileCountUSB, selectedFileUSB);
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_USB_MAIN;
        scrollOffset = 0;
        menuInitializedUSB = 0;
        file_read = 0;
        displayMENU(menuUsb, 2);
    }
}

uint8_t get_modifier_flag(const char *mod) {
    if (strcmp(mod, "CTRL") == 0) return 0x01;
    if (strcmp(mod, "SHIFT") == 0) return 0x02;
    if (strcmp(mod, "ALT") == 0) return 0x04;
    if (strcmp(mod, "GUI") == 0) return 0x08;
    return 0x00;
}

int usbAttack = 0;
int btn_state_usb = 0;

void parse_and_execute(char *line) {
    char *newline = strchr(line, '\n');
    if (newline) *newline = '\0';
    char needed[640];
    snprintf(needed, sizeof(needed), "parser: %s\r\n", line);
	HAL_UART_Transmit(&huart2, (uint8_t *)needed, strlen(needed), 1000);

    if (strncmp(line, "DELAY ", 6) == 0) {
        int delay_ms = atoi(line + 6);
        HAL_Delay(delay_ms);
    } else if (strncmp(line, "HOLD ", 5) == 0) {
        const char *but = line + 5;
        hold_key(but);
    } else if (strncmp(line, "RELEASE ", 8) == 0) {
        release_key();
    } else if (strncmp(line, "STRING ", 7) == 0) {
        const char *text = line + 7;
        send_command(text);
    } else if (strncmp(line, "ENTER", 5) == 0) {
        send_key(0x28);
    } else if (strncmp(line, "CMD", 3) == 0) {
        open_cmd();
    } else {
        char *token = strtok(line, " ");
        uint8_t modifier = 0;
        char *key = NULL;

        while (token) {
            if (strcmp(token, "CTRL") == 0 || strcmp(token, "SHIFT") == 0 || strcmp(token, "ALT") == 0 || strcmp(token, "GUI") == 0) {
                modifier |= get_modifier_flag(token);
            } else {
                key = token;
            }
            token = strtok(NULL, " ");
        }

        if (key != NULL) {
        	keyboardReportDes keycode = get_hid_code(key);
            send_key_with_modifier(modifier | keycode.MODIFIER, keycode.KEYCODE1);
        } else {
            printf("Неизвестная команда: %s\n", line);
        }
    }
}


void execute_script(int fileIndex) {
    FIL file;
    FRESULT res;
    char line[128];

    sd_cs_low();
    mount_fileSystem();

    if (fileIndex < 0 || fileIndex >= fileCountUSB) {
		printf("Invalid file index\n");
		HAL_UART_Transmit(&huart2, "Invalid file index\n", strlen("Invalid file index\n"), 1000);
		return;
	}

	char fileName[64];
	char needed[1000];
	snprintf(fileName, sizeof(fileName), "/USB/%s", fileListUSB[fileIndex]);

    res = f_open(&file, fileName, FA_READ);
    if (res != FR_OK) {
        printf("Не удалось открыть файл: %d\n", res);
        return;
    }

    while (f_gets(line, sizeof(line), &file)) {

        if (strncmp(line, "LOOP ", 5) == 0) {
            int loop_count = atoi(line + 5);  // �?спользуем 5, не 6 (без пробела в конце условия)
            char *loop_commands[100];
            int command_count = 0;

            while (f_gets(line, sizeof(line), &file)) {
                if (strncmp(line, "ENDLOOP", 7) == 0) break;

                loop_commands[command_count] = strdup(line);
                command_count++;
                if (command_count >= 100) break;
            }

            for (int i = 0; i < loop_count; i++) {
                for (int j = 0; j < command_count; j++) {
                	snprintf(needed, sizeof(needed), "for loop: %s\r\n", loop_commands[j]);
                	HAL_UART_Transmit(&huart2, (uint8_t *)needed, strlen(needed), 1000);
                    parse_and_execute(loop_commands[j]);
                }
            }

            for (int j = 0; j < command_count; j++) {
                free(loop_commands[j]);
            }

        } else {
        	snprintf(needed, sizeof(needed), "else: %s\r\n", line);
        	HAL_UART_Transmit(&huart2, (uint8_t *)needed, strlen(needed), 1000);
            parse_and_execute(line);
        }
    }


    f_close(&file);
    sd_cs_high();
}

void displayUSBMenu() {
	static int ontime = 0;

	if (!usbAttack) {
		ssd1306_Fill(0);
		displayStringAtPos(0, 0, "Start Attack");
		ssd1306_UpdateScreen();
		usbAttack = 1;
	}

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET && ontime == 0) {
    	ontime = 1;

		execute_script(selectedFileUSB);
		displayStringAtPos(0, 15, "Sending Stopped");
		ssd1306_UpdateScreen();
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_SET){
    	ontime = 0;
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		HAL_Delay(200);
		usbAttack = 0;
		currentMenu = MENU_USB_MAIN;
		displayMENU(menuUsb, 2);
	}
}

void processUSBMEnu(){
	if (!usbInit) {
		currentMenu = MENU_USB_MAIN;
		displayMENU(menuUsb, 2);
		usbInit = 1;
		return;
	}

	const int totalItems = 2;

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		selectedItem = (selectedItem - 1 + totalItems) % totalItems; // Перемещение вверх
		displayMENU(menuUsb, 2);
		HAL_Delay(150);
	}

	// Кнопка "Вниз"
	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		selectedItem = (selectedItem + 1) % totalItems; // Перемещение вниз
		displayMENU(menuUsb, 2);
		HAL_Delay(150);
	}

	// Кнопка "Выбор"
	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		switch (selectedItem) {
			case 0:
				currentMenu = MENU_USB_ATTACK;
				selectedItem = 0;
				break;
			case 1:
				currentMenu = MENU_SEL_FILE_USB;
				selectedItem = 0;
				break;
		}
	}

	// Кнопка "Назад"
	if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		HAL_Delay(200);
		currentMenu = MENU_MAIN;
		selectedItem = 0;
		usbInit = 0;
		displayMainMenu();
	}

}
