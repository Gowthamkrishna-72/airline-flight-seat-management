#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

void initConsole() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void clearScreen() {
    // Use ANSI escape sequences instead of system("cls") to avoid spawning a shell
    printf("\033[2J\033[H");
    fflush(stdout);
}

void pauseForUser() {
    printf(COL_GREY "\nPress Enter to continue..." COL_RESET);
    fflush(stdout);
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int readLine(char *buf, size_t size) {
    if (!buf || size == 0) {
        return 0;
    }
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        len--;
    } else {
        // Flush remainder of line from stdin if input exceeded buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
    return 1;
}

int readInt(const char *prompt, int *outValue) {
    char line[64];
    while (1) {
        if (prompt) {
            printf("%s", prompt);
            fflush(stdout);
        }
        if (!readLine(line, sizeof(line))) {
            return 0; // EOF
        }
        trimWhitespace(line);
        if (line[0] == '\0') {
            printf(COL_RED "Input cannot be empty. Please enter a number.\n" COL_RESET);
            continue;
        }
        char *endptr = NULL;
        errno = 0;
        long val = strtol(line, &endptr, 10);
        if (*endptr != '\0' || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
            printf(COL_RED "Invalid input. Please enter a valid integer.\n" COL_RESET);
            continue;
        }
        *outValue = (int)val;
        return 1;
    }
}

int readValidatedString(const char *prompt, char *buf, size_t size,
                        int allowSpaces, int allowComma) {
    char line[512];
    while (1) {
        if (prompt) {
            printf("%s", prompt);
            fflush(stdout);
        }
        if (!readLine(line, sizeof(line))) {
            buf[0] = '\0';
            return 0; // EOF
        }
        trimWhitespace(line);
        if (line[0] == '\0') {
            printf(COL_RED "Input cannot be empty. Please try again.\n" COL_RESET);
            continue;
        }
        if (!allowSpaces && strchr(line, ' ') != NULL) {
            printf(COL_RED "Spaces are not allowed in this field.\n" COL_RESET);
            continue;
        }
        if (!allowComma && strchr(line, ',') != NULL) {
            printf(COL_RED "Commas (,) are not allowed in this field.\n" COL_RESET);
            continue;
        }
        // Reject, rather than silently cut off, input that does not fit
        if (strlen(line) >= size) {
            printf(COL_RED "Input is too long (maximum %lu characters).\n" COL_RESET,
                   (unsigned long)(size - 1));
            continue;
        }
        memcpy(buf, line, strlen(line) + 1);
        return 1;
    }
}

void toUpperStr(char *s) {
    if (!s) return;
    for (size_t i = 0; s[i] != '\0'; i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

void trimWhitespace(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, len - start + 1);
    }
}

int equalsIgnoreCase(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int containsIgnoreCase(const char *haystack, const char *needle) {
    if (!haystack || !needle) return 0;
    if (*needle == '\0') return 1;

    size_t hLen = strlen(haystack);
    size_t nLen = strlen(needle);
    if (nLen > hLen) return 0;

    for (size_t i = 0; i <= hLen - nLen; i++) {
        size_t j = 0;
        while (j < nLen &&
               tolower((unsigned char)haystack[i + j]) == tolower((unsigned char)needle[j])) {
            j++;
        }
        if (j == nLen) {
            return 1;
        }
    }
    return 0;
}

int isValidFlightID(const char *id) {
    if (!id) return 0;
    size_t len = strlen(id);
    if (len < 2 || len > 9) return 0;
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)id[i])) {
            return 0;
        }
    }
    return 1;
}

static int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int isValidDate(const char *date) {
    if (!date || strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)date[i])) return 0;
    }

    int year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 +
               (date[2] - '0') * 10 + (date[3] - '0');
    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;

    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDays = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year)) {
        maxDays = 29;
    }
    return day >= 1 && day <= maxDays;
}

int isValidTime(const char *timeStr) {
    if (!timeStr || strlen(timeStr) != 5) return 0;
    if (timeStr[2] != ':') return 0;
    if (!isdigit((unsigned char)timeStr[0]) || !isdigit((unsigned char)timeStr[1]) ||
        !isdigit((unsigned char)timeStr[3]) || !isdigit((unsigned char)timeStr[4])) {
        return 0;
    }
    int hour = (timeStr[0] - '0') * 10 + (timeStr[1] - '0');
    int minute = (timeStr[3] - '0') * 10 + (timeStr[4] - '0');
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

int isValidGate(const char *gate) {
    if (!gate) return 0;
    size_t len = strlen(gate);
    if (len < 1 || len > 9) return 0;
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)gate[i])) {
            return 0;
        }
    }
    return 1;
}

int isValidCity(const char *city) {
    if (!city) return 0;
    size_t len = strlen(city);
    if (len < 1 || len > 29) return 0;
    return strchr(city, ',') == NULL;
}

int isValidStatus(const char *status) {
    if (!status) return 0;
    size_t len = strlen(status);
    if (len < 1 || len > 39) return 0;
    return strchr(status, ',') == NULL;
}

int replaceFile(const char *tmpPath, const char *destPath) {
#ifdef _WIN32
    // rename() on Windows cannot overwrite an existing file
    return MoveFileExA(tmpPath, destPath, MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return rename(tmpPath, destPath) == 0;
#endif
}

void getDataFilePath(const char *filename, char *outPath, size_t outSize) {
    if (!filename || !outPath || outSize == 0) return;

    // Prevent path traversal in filename argument
    if (strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL ||
        strstr(filename, "..") != NULL) {
        outPath[0] = '\0';
        return;
    }

    const char *envDir = getenv("IOP_DATA_DIR");
    if (envDir && envDir[0] != '\0') {
        size_t len = strlen(envDir);
        char sep = (envDir[len - 1] == '/' || envDir[len - 1] == '\\') ? '\0' : '/';
        if (sep) {
            snprintf(outPath, outSize, "%s/%s", envDir, filename);
        } else {
            snprintf(outPath, outSize, "%s%s", envDir, filename);
        }
        return;
    }

    // Check data/<filename> first
    snprintf(outPath, outSize, "data/%s", filename);
    FILE *probe = fopen(outPath, "r");
    if (probe) {
        fclose(probe);
        return;
    }

    // Fallback to current working directory
    snprintf(outPath, outSize, "%s", filename);
}
