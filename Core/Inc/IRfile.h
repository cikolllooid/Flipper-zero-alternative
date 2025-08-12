#ifndef IRFILE_H
#define IRFILE_H

#include "IRremote.h"
#include "main.h"

void files_read(char *arg, char fileList[MAX_FILES][MAX_FILENAME_LENGTH], uint8_t *fileCount);
decode_type_t getProtocolFromString(const char* protocolStr);
void readFileAndParseData(int fileIndex);
int getNextAvailableFileIndex(const char *baseName);
void processFileREADMenu();
void saveToFile(int fileIndex);
void processButtonsIRFILE();
void IRRead();
void IRTrans();
void processIRMEnu();
void displayIRSAVEFILEMenu();

#endif // IRFILE_H
