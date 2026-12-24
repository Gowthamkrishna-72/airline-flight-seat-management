#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

// ANSI Color Codes
#define COL_RED       "\033[1;31m"
#define COL_GREEN     "\033[1;32m"
#define COL_YELLOW    "\033[1;33m"
#define COL_BLUE      "\033[1;34m"
#define COL_HOTPINK   "\033[1;35m"
#define COL_CYAN      "\033[1;36m"
#define COL_SKYBLUE   "\033[1;38;2;0;170;255m"
#define COL_PURPLE    "\033[1;38;2;180;0;255m"
#define COL_AMBER     "\033[1;38;2;255;200;0m"
#define COL_MINTGREEN "\033[1;38;2;0;255;120m"
#define COL_SOFTRED   "\033[1;38;2;255;80;80m"
#define COL_WHITEBOLD "\033[1;97m"
#define COL_GREY      "\033[0;38;2;150;150;150m"
#define COL_RESET     "\033[0m"

// Console & Screen
void initConsole();
void clearScreen();
void pauseForUser();

// Safe Input Helpers
int readLine(char *buf, size_t size);
int readInt(const char *prompt, int *outValue);
int readValidatedString(const char *prompt, char *buf, size_t size,
                        int allowSpaces, int allowComma);

// String Utilities
void toUpperStr(char *s);
void trimWhitespace(char *s);
int equalsIgnoreCase(const char *a, const char *b);
int containsIgnoreCase(const char *haystack, const char *needle);

// Domain Validation
int isValidFlightID(const char *id);
int isValidDate(const char *date);
int isValidTime(const char *timeStr);
int isValidGate(const char *gate);
int isValidCity(const char *city);
int isValidStatus(const char *status);

// Atomically move tmpPath over destPath (destPath is kept if this fails)
int replaceFile(const char *tmpPath, const char *destPath);

// Data Path Resolution
void getDataFilePath(const char *filename, char *outPath, size_t outSize);

#endif // UTILS_H
