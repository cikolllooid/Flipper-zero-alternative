#include "IRfile.h"
#include "Icons.h"
#include "SDcard.h"
#include "main.h"

char* menuTitlesIR[3] = {"Trans", "Read", "Select File" };

int menuInitialized = 0;
int meganight = 0;
uint8_t fileCount = 0;
char fileList[MAX_FILES][MAX_FILENAME_LENGTH];
int selectedFile = 0;

void files_read(char *arg, char fileList[MAX_FILES][MAX_FILENAME_LENGTH], uint8_t *fileCount) {
	sd_cs_low();
    mount_fileSystem();
    FRESULT res;
    DIR dir;
    FILINFO fno;

    *fileCount = 0;

    res = f_opendir(&dir, arg);
    if (res == FR_OK) {
        while (1) {
            res = f_readdir(&dir, &fno);
            if (res != FR_OK) {
                printf("Error reading directory, code: %d\n", res);
                sd_cs_high();
                break;
            }
            if (fno.fname[0] == 0) {
                break;
            }

            if (!(fno.fattrib & AM_DIR) && *fileCount < MAX_FILES) {
                strncpy(fileList[*fileCount], fno.fname, MAX_FILENAME_LENGTH - 1);
                fileList[*fileCount][MAX_FILENAME_LENGTH - 1] = '\0';
                (*fileCount)++;
            }
        }
        f_closedir(&dir);
    } else {
        printf("Failed to open directory\n");
    }
    unmount_fileSystem();
    sd_cs_high();
}


decode_type_t savedProtocol = UNUSED;
uint32_t savedCode;

decode_type_t getProtocolFromString(const char* protocolStr) {
    if (strcmp(protocolStr, "RC5") == 0) {
        return RC5;
    } else if (strcmp(protocolStr, "RC6") == 0) {
        return RC6;
    } else if (strcmp(protocolStr, "NEC") == 0) {
        return NEC;
    } else if (strcmp(protocolStr, "SONY") == 0) {
        return SONY;
    } else if (strcmp(protocolStr, "PANASONIC") == 0) {
        return PANASONIC;
    } else if (strcmp(protocolStr, "JVC") == 0) {
        return JVC;
    } else if (strcmp(protocolStr, "SAMSUNG") == 0) {
        return SAMSUNG;
    } else if (strcmp(protocolStr, "WHYNTER") == 0) {
        return WHYNTER;
    } else if (strcmp(protocolStr, "AIWA_RC_T501") == 0) {
        return AIWA_RC_T501;
    } else if (strcmp(protocolStr, "LG") == 0) {
        return LG;
    } else if (strcmp(protocolStr, "SANYO") == 0) {
        return SANYO;
    } else if (strcmp(protocolStr, "MITSUBISHI") == 0) {
        return MITSUBISHI;
    } else if (strcmp(protocolStr, "DISH") == 0) {
        return DISH;
    } else if (strcmp(protocolStr, "SHARP") == 0) {
        return SHARP;
    } else if (strcmp(protocolStr, "DENON") == 0) {
        return DENON;
    } else if (strcmp(protocolStr, "PRONTO") == 0) {
        return PRONTO;
    } else {
        return UNKNOWN;
    }
}

#define MAX_CODES 100

uint32_t codes[MAX_CODES];
int code_count = 0;

void readFileAndParseData(int fileIndex) {
    sd_cs_low();
    mount_fileSystem();

    if (fileIndex < 0 || fileIndex >= fileCount) {
        printf("Invalid file index\n");
        HAL_UART_Transmit(&huart2, "Invalid file index\n", strlen("Invalid file index\n"), 1000);
        return;
    }

    char fileName[20];
    snprintf(fileName, sizeof(fileName), "/IR/%s", fileList[fileIndex]);

    FIL fil;
    FRESULT fres;
    char protocolStr[20] = {0};
    uint32_t code = 0;

    fres = f_open(&fil, fileName, FA_READ);
    if (fres != FR_OK) {
        printf("Error opening file %s\n", fileName);
        HAL_UART_Transmit(&huart2, "Error opening file\n", strlen("Error opening file\n"), 1000);
        return;
    }

    char buffer[128];

    while (f_gets(buffer, sizeof(buffer), &fil)) {
        char *line = buffer;
        while (*line == ' ') line++;
        char *end = line + strlen(line) - 1;
        while (end > line && (*end == '\n' || *end == '\r' || *end == ' ')) {
            *end = '\0';
            end--;
        }

        if (strncmp(line, "protocol:", 9) == 0) {
            sscanf(line + 9, " %s", protocolStr);
        } else if (strncmp(line, "code:", 5) == 0) {
            if (code_count < MAX_CODES){
				sscanf(line + 5, " %lx", &code);
				codes[code_count] = code;
				code_count++;
            }
        }
    }

    f_close(&fil);
    unmount_fileSystem();
    sd_cs_high();

    if (protocolStr[0]) {
        savedProtocol = getProtocolFromString(protocolStr);
        printf("Saved protocol: %d, Saved code: %lu\n", savedProtocol, savedCode);
        HAL_UART_Transmit(&huart2, "Data parsed successfully\n", strlen("Data parsed successfully\n"), 1000);
    } else {
        printf("Error reading protocol/code from file %s\n", fileName);
        HAL_UART_Transmit(&huart2, "Error reading protocol/code\n", strlen("Error reading protocol/code\n"), 1000);
    }
}


int fileIndex = 1;
const char *baseName = "IR_";

int getNextAvailableFileIndex(const char *baseName) {
    sd_cs_low();
	mount_fileSystem();
    char fileName[32];
    FRESULT res;
    FILINFO fno;
    while (1) {
        snprintf(fileName, sizeof(fileName), "/IR/%s%d", baseName, fileIndex);
        res = f_stat(fileName, &fno);
        if (res == FR_NO_FILE) {
        	HAL_UART_Transmit(&huart2, "Error: Unable to open file %s\n", 28, 1000);
            break;
        }
        fileIndex++;
    }

    unmount_fileSystem();
    sd_cs_high();
    return fileIndex;
}

char buffdf[30];

void processFileREADMenu() {
    if (!meganight) {
        currentMenu = MENU_FILE_SELECT;
        file_read = 1;
        meganight = 1;
        displayFILEREADMenu("/IR", fileList, &fileCount, selectedFile); // Отображаем меню
        return;
    }

    const int maxVisibleItems = 3;

    // Кнопка "Вверх"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFile = (selectedFile - 1 + fileCount) % fileCount; // Перемещение вверх
		if (selectedFile < scrollOffset) {
			scrollOffset = selectedFile; // Прокрутка вверх
		}
        displayFILEREADMenu("/IR", fileList, &fileCount, selectedFile);
        HAL_Delay(150);
    }

    // Кнопка "Вниз"
    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
        HAL_Delay(100);
        file_read = 0;
        selectedFile = (selectedFile + 1) % fileCount; // Перемещение вниз
		if (selectedFile >= scrollOffset + maxVisibleItems) {
			scrollOffset = selectedFile - maxVisibleItems + 1; // Прокрутка вниз
		}
        displayFILEREADMenu("/IR", fileList, &fileCount, selectedFile);
        HAL_Delay(150);
    }

    // Кнопка выбора (ROW_PIN3)
    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_IR;
        scrollOffset = 0;
        meganight = 0;
        file_read = 0;
        displayMENU(menuTitlesIR, 3);
    }
}

static char *decode_str[] = {"UNUSED", "UNKNOWN", "RC5", "RC6", "NEC", "SONY", "PANASONIC", "JVC", "SAMSUNG", "WHYNTER", "AIWA_RC_T501", "LG", "SANYO", "MITSUBISHI", "DISH", "SHARP", "DENON", "PRONTO"};

void saveToFile(int fileIndex) {
    sd_cs_low();
    mount_fileSystem();
    FIL fil;
    UINT bytes_written;
    char fileName[20];
    snprintf(fileName, sizeof(fileName), "/IR/IR_%d.TXT", fileIndex);

    FRESULT fres = f_open(&fil, fileName, FA_WRITE | FA_CREATE_ALWAYS);
    if (fres != FR_OK) {
        sd_cs_high();
        return;
    }

    char data[128];
    snprintf(data, sizeof(data),
             "protocol: %s\n"
             "code: %p\n",
             decode_str[results.decode_type + 1], (void*)results.value);

    fres = f_write(&fil, data, strlen(data), &bytes_written);
    if (fres != FR_OK || bytes_written != strlen(data)) {
        char errorMsg[100];
        snprintf(errorMsg, sizeof(errorMsg),
                 "Error: Unable to write data to file %s (code: %d)\n", fileName, fres);
        HAL_UART_Transmit(&huart2, (uint8_t*)errorMsg, strlen(errorMsg), 1000);
        sd_cs_high();
    } else {
        char successMsg[50];
        snprintf(successMsg, sizeof(successMsg), "Data successfully written to %s\n", fileName);
        HAL_UART_Transmit(&huart2, (uint8_t*)successMsg, strlen(successMsg), 1000);
    }

    f_close(&fil);
    unmount_fileSystem();
    sd_cs_high();

    char finalMsg[50];
    snprintf(finalMsg, sizeof(finalMsg), "Data saved to %s\n", fileName);
    HAL_UART_Transmit(&huart2, (uint8_t*)finalMsg, strlen(finalMsg), 1000);
}

int start_ir = 0;
int button_state = 0;
static uint8_t IrInit = 0;
int IRInitializedFILE = 0;

void processButtonsIRFILE() {
	if (!IRInitializedFILE) {
		currentMenu = MENU_FILE_IR_SAVE;
		displayIRSAVEFILEMenu();
		IRInitializedFILE = 1;
		return;
	}
	const int totalItems = 2;
	const int maxVisibleItems = 3;

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) { // Вверх
        HAL_Delay(100);
        selectedItem = (selectedItem - 1 + totalItems) % totalItems;
        if (selectedItem < scrollOffset) {
			scrollOffset = selectedItem;
		}
        displayIRSAVEFILEMenu();
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) { // Вниз
        HAL_Delay(100);
        selectedItem = (selectedItem + 1) % totalItems;
        if (selectedItem >= scrollOffset + maxVisibleItems) {
            scrollOffset = selectedItem - maxVisibleItems + 1;
        }
        displayIRSAVEFILEMenu();
        HAL_Delay(150);
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
        HAL_Delay(100);
		if (selectedItem == 0) {
			int availableIndex = getNextAvailableFileIndex(baseName);
			saveToFile(availableIndex);
			HAL_Delay(1000);
			fileIndex = availableIndex;
			HAL_Delay(200);
			currentMenu = MENU_RECEIVER;
			scrollOffset = 0;
			IRInitializedFILE = 0;
		} else if (selectedItem == 1) {
			selectedItem = 0;
			HAL_Delay(200);
			currentMenu = MENU_RECEIVER;
			scrollOffset = 0;
			IRInitializedFILE = 0;
		}
		scrollOffset = 0;
    }

}

void IRRead() {
    if (!IrInit) {
        ssd1306_Fill(0);
        displayStringAtPos(0, 0, "Start Read");
        ssd1306_UpdateScreen();
        IrInit = 1;
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
        if (button_state == 0) {
            HAL_Delay(50);
            start_ir = !start_ir;
            button_state = 1;

            if (start_ir) {
                displayStringAtPos(0, 15, "Reading Started");
            } else {
                displayStringAtPos(0, 15, "Reading Stopped");
            }
            ssd1306_UpdateScreen();
        }
    } else {
        button_state = 0;
    }

    if (my_decode(&results) && start_ir == 1) {
    	HAL_UART_Transmit(&huart2, (uint8_t*)"Decoding started\n", 17, 100);
        HAL_Delay(300);
        my_resume();
        start_ir = 0;
        IrInit = 0;
        HAL_Delay(300);
        currentMenu = MENU_FILE_IR_SAVE;
        processButtonsIRFILE();
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
    	HAL_UART_Transmit(&huart2, (uint8_t*)"Exiting IRRead()\n", 17, 100);
        HAL_Delay(200);
        currentMenu = MENU_IR;
        selectedItem = 0;
        start_ir = 0;
        IrInit = 0;
        displayMENU(menuTitlesIR, 3);
    }
}

void IRTrans() {
    static int file_loaded = 0;
    static int indx = 0;

    if (!IrInit) {
        ssd1306_Fill(0);
        displayStringAtPos(0, 0, "Start Sending");
        ssd1306_UpdateScreen();
        IrInit = 1;
    }

    if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
        if (button_state == 0) {
            HAL_Delay(100);
            start_ir = !start_ir;
            button_state = 1;

            if (start_ir) {
                displayStringAtPos(0, 15, "Sending Started");
                file_loaded = 0;
            } else {
                displayStringAtPos(0, 15, "Sending Stopped");
            }
            ssd1306_UpdateScreen();
        }
    } else {
        button_state = 0;
    }

    if (start_ir == 1) {
        if (!file_loaded) {
            readFileAndParseData(selectedFile);
            file_loaded = 1;
        }
        if (indx >= code_count){
        	indx = 0;
        }

        uint32_t cod_but = codes[indx];
        decode_type_t protocol = savedProtocol;

        switch (protocol) {
            case SAMSUNG:
                sendSAMSUNG(cod_but, 32);
                break;
            case NEC:
                sendNEC(cod_but, 32);
                break;
            case RC5:
                sendRC5(cod_but, 32);
                break;
            case RC6:
                sendRC6(cod_but, 32);
                break;
            case SONY:
                sendSony(cod_but, 32);
                break;
            case PANASONIC:
                sendPanasonic(cod_but, 32);
                break;
            case JVC:
                sendJVC(cod_but, 32, 10);
                break;
            case WHYNTER:
                sendWhynter(cod_but, 32);
                break;
            case AIWA_RC_T501:
                sendAiwaRCT501(cod_but);
                break;
            case LG:
                sendLG(cod_but, 32);
                break;
            case DISH:
                sendDISH(cod_but, 32);
                break;
            case SHARP:
                sendSharpRaw(cod_but, 32);
                break;
            case DENON:
                sendDenon(cod_but, 32);
                HAL_Delay(500);
                break;
            default:
                printf("Unknown protocol: %d\n", protocol);
                HAL_UART_Transmit(&huart2, "CHMO", 4, 1000);
                break;
        }

        my_enableIRIn();
        indx++;
        HAL_Delay(500);
    }

    if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
        HAL_Delay(200);
        currentMenu = MENU_IR;
        memset(codes, 0, sizeof(codes));
        code_count = 0;
        selectedItem = 0;
        IrInit = 0;
        displayMENU(menuTitlesIR, 3);
    }
}

void processIRMEnu(){
	if (!menuInitialized) {
		currentMenu = MENU_IR;
		displayMENU(menuTitlesIR, 3);
		menuInitialized = 1;
		return;
	}

	const int totalItems = 3;

	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN2) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		selectedItem = (selectedItem - 1 + totalItems) % totalItems; // Перемещение вверх
		displayMENU(menuTitlesIR, 3);
		HAL_Delay(150);
	}

	// Кнопка "Вниз"
	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		selectedItem = (selectedItem + 1) % totalItems; // Перемещение вниз
		displayMENU(menuTitlesIR, 3);
		HAL_Delay(150);
	}

	// Кнопка "Выбор"
	if (HAL_GPIO_ReadPin(GPIOA, ROW_PIN1) == GPIO_PIN_RESET) {
		HAL_Delay(100);
		switch (selectedItem) {
			case 0:
				currentMenu = MENU_TRANSIEVER;
				selectedItem = 0;
				break;
			case 1:
				currentMenu = MENU_RECEIVER;
				selectedItem = 0;
				break;
			case 2:
				currentMenu = MENU_FILE_SELECT;
				selectedItem = 0;
				break;
		}
	}

	// Кнопка "Назад"
	if (HAL_GPIO_ReadPin(GPIOB, ROW_PIN3) == GPIO_PIN_RESET) {
		HAL_Delay(200);
		currentMenu = MENU_MAIN;
		selectedItem = 0;
		menuInitialized = 0;
		displayMainMenu();
	}

}

void displayIRSAVEFILEMenu(){
	ssd1306_Fill(0);
	displayStringAtPos(0, 0, "Save to file?");

	const int firstItemOffsetY = 16;
	const int totalItems = 2;

	const char* menuTitles[2] = {"YES", "NO" };

	if (selectedItem < 0) selectedItem = 0;
	if (selectedItem >= totalItems) selectedItem = totalItems - 1;

	for (int i = 0; i < totalItems; i++) {
		int yPos = firstItemOffsetY + i * (iconSize + spacingBetweenItems);

		if (i == selectedItem) {
			ssd1306_DrawBitmap(1, yPos, epd_bitmap__item_sel_background, backgroundWidth, backgroundHeight, White);
		}

		displayStringAtPos(2 + iconSize + iconTextSpacing, yPos + (iconSize / 4), menuTitles[i]);
	}

	ssd1306_UpdateScreen();

}
