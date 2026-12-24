#include "seats.h"
#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int extractSeatNumber(const char *seat) {
    if (!seat || seat[0] == '\0' || seat[1] == '\0') {
        return -1;
    }
    int num = 0;
    for (int i = 1; seat[i] != '\0'; i++) {
        if (!isdigit((unsigned char)seat[i])) {
            return -1;
        }
        num = num * 10 + (seat[i] - '0');
    }
    return num;
}

void initSeats(SeatMap &map, const char *flightID) {
    if (flightID) {
        strncpy(map.flightID, flightID, sizeof(map.flightID) - 1);
        map.flightID[sizeof(map.flightID) - 1] = '\0';
        toUpperStr(map.flightID);
    } else {
        map.flightID[0] = '\0';
    }
    for (int i = 0; i < TOTAL_ROWS; i++) {
        for (int j = 0; j < MAX_SEATS_PER_ROW; j++) {
            map.grid[i][j] = '_';
        }
    }
}

int parseSeatCode(const char *seat, int *rowIndexOut, int *colIndexOut) {
    if (!seat) return 0;
    size_t len = strlen(seat);
    if (len < 2 || len > 3) {
        return 0;
    }

    char rowLetter = (char)toupper((unsigned char)seat[0]);
    if (rowLetter < 'A' || rowLetter > 'T') {
        return 0;
    }

    int rowIndex = rowLetter - 'A';
    int num = extractSeatNumber(seat);
    if (num < 1) {
        return 0;
    }

    int maxCols = (rowIndex < BUSINESS_ROWS) ? 4 : 6;
    if (num > maxCols) {
        return 0;
    }

    if (rowIndexOut) *rowIndexOut = rowIndex;
    if (colIndexOut) *colIndexOut = num - 1;
    return 1;
}

int isValidSeatCode(const char *seat) {
    return parseSeatCode(seat, NULL, NULL);
}

static int isFlightHeaderLine(const char *line, const char *flightID) {
    if (!line || !flightID) return 0;
    if (strncmp(line, "#FLIGHT ", 8) != 0) {
        return 0;
    }
    char lineID[32];
    strncpy(lineID, line + 8, sizeof(lineID) - 1);
    lineID[sizeof(lineID) - 1] = '\0';
    trimWhitespace(lineID);
    return equalsIgnoreCase(lineID, flightID);
}

int loadSeats(SeatMap &map, const char *flightID, const char *filepath) {
    initSeats(map, flightID);
    if (!flightID || !filepath || filepath[0] == '\0') {
        return 0;
    }

    FILE *f = fopen(filepath, "r");
    if (!f) {
        return 0;
    }

    char line[256];
    int found = 0;

    while (fgets(line, sizeof(line), f)) {
        if (!found) {
            if (isFlightHeaderLine(line, flightID)) {
                found = 1;
            }
            continue;
        }

        // A new header also ends the section, in case "#END" is missing
        if (strstr(line, "#END") != NULL || strncmp(line, "#FLIGHT ", 8) == 0) {
            break;
        }

        if (line[0] >= 'A' && line[0] <= 'T') {
            int r = line[0] - 'A';
            int maxCols = (r < BUSINESS_ROWS) ? 4 : 6;
            int c = 0;
            size_t idx = 1;

            while (line[idx] != '\0' && line[idx] != '\n' && line[idx] != '\r' && c < maxCols) {
                if (line[idx] == 'X' || line[idx] == '_') {
                    map.grid[r][c++] = line[idx];
                }
                idx++;
            }
        }
    }

    fclose(f);
    return found;
}

int saveSeats(const SeatMap &map, const char *filepath) {
    if (!filepath || filepath[0] == '\0' || map.flightID[0] == '\0') {
        return 0;
    }

    char tmpPath[512];
    snprintf(tmpPath, sizeof(tmpPath), "%s.tmp", filepath);

    FILE *f1 = fopen(filepath, "r");
    if (!f1 && errno != ENOENT) {
        printf(COL_SOFTRED "ERROR: Cannot read the seat file, so it will not be overwritten.\n" COL_RESET);
        return 0;
    }
    FILE *f2 = fopen(tmpPath, "w");
    if (!f2) {
        if (f1) fclose(f1);
        printf(COL_SOFTRED "ERROR: Cannot open temporary seat file for writing.\n" COL_RESET);
        return 0;
    }

    char line[256];
    int skip = 0;
    int needNewline = 0;
    int readError = 0;

    if (f1) {
        while (fgets(line, sizeof(line), f1)) {
            if (!skip && isFlightHeaderLine(line, map.flightID)) {
                skip = 1;
                continue;
            }
            if (skip && strstr(line, "#END") != NULL) {
                skip = 0;
                continue;
            }
            // Another flight's header ends a section that is missing "#END"
            if (skip && strncmp(line, "#FLIGHT ", 8) == 0 &&
                !isFlightHeaderLine(line, map.flightID)) {
                skip = 0;
            }
            if (!skip) {
                fputs(line, f2);
                size_t n = strlen(line);
                needNewline = n > 0 && line[n - 1] != '\n';
            }
        }
        readError = ferror(f1);
        fclose(f1);
    }

    if (needNewline) {
        fputc('\n', f2);
    }
    fprintf(f2, "#FLIGHT %s\n", map.flightID);
    for (int r = 0; r < TOTAL_ROWS; r++) {
        fprintf(f2, "%c ", 'A' + r);
        int maxCols = (r < BUSINESS_ROWS) ? 4 : 6;
        for (int c = 0; c < maxCols; c++) {
            fprintf(f2, "%c ", map.grid[r][c]);
        }
        fprintf(f2, "\n");
    }
    fprintf(f2, "#END\n");

    int writeFailed = ferror(f2);
    if (fclose(f2) != 0 || writeFailed || readError) {
        remove(tmpPath);
        printf(COL_SOFTRED "ERROR: Failed to save seat layout.\n" COL_RESET);
        return 0;
    }

    if (!replaceFile(tmpPath, filepath)) {
        printf(COL_SOFTRED "ERROR: Could not finalize seat layout file.\n" COL_RESET);
        return 0;
    }

    return 1;
}

int bookSeatCode(SeatMap &map, const char *seat) {
    int r = -1, c = -1;
    if (!parseSeatCode(seat, &r, &c)) {
        return -1; // Invalid seat
    }
    if (map.grid[r][c] == 'X') {
        return 0; // Already booked
    }
    map.grid[r][c] = 'X';
    return 1; // Booked
}

int cancelSeatCode(SeatMap &map, const char *seat) {
    int r = -1, c = -1;
    if (!parseSeatCode(seat, &r, &c)) {
        return -1; // Invalid seat
    }
    if (map.grid[r][c] == '_') {
        return 0; // Already available
    }
    map.grid[r][c] = '_';
    return 1; // Cancelled
}

void countAvailableSeats(const SeatMap &map, int *bizAvail, int *ecoAvail) {
    int b = 0, e = 0;
    for (int r = 0; r < BUSINESS_ROWS; r++) {
        for (int c = 0; c < 4; c++) {
            if (map.grid[r][c] == '_') b++;
        }
    }
    for (int r = BUSINESS_ROWS; r < TOTAL_ROWS; r++) {
        for (int c = 0; c < 6; c++) {
            if (map.grid[r][c] == '_') e++;
        }
    }
    if (bizAvail) *bizAvail = b;
    if (ecoAvail) *ecoAvail = e;
}

void showSeats(const SeatMap &map) {
    int bizAvail = 0, ecoAvail = 0;
    countAvailableSeats(map, &bizAvail, &ecoAvail);

    printf(COL_SKYBLUE "\nFlight ID: %s\n" COL_RESET, map.flightID);
    printf(COL_GREY "Legend: " COL_GREEN "_ = Available" COL_GREY " | " COL_SOFTRED "X = Booked\n" COL_RESET);
    printf(COL_YELLOW "Availability: Business %d/16 | Economy %d/96\n" COL_RESET,
           bizAvail, ecoAvail);

    printf("\n" COL_SKYBLUE "==================== BUSINESS CLASS ====================" COL_RESET "\n");
    printf(COL_AMBER "  1 2   3 4" COL_RESET "\n");

    for (int i = 0; i < BUSINESS_ROWS; i++) {
        printf(COL_PURPLE "%c " COL_RESET, 'A' + i);
        printf("%s%c%s ", map.grid[i][0] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][0], COL_RESET);
        printf("%s%c%s   ", map.grid[i][1] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][1], COL_RESET);
        printf("%s%c%s ", map.grid[i][2] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][2], COL_RESET);
        printf("%s%c%s\n", map.grid[i][3] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][3], COL_RESET);
    }

    printf("\n" COL_SKYBLUE "==================== ECONOMY CLASS =====================" COL_RESET "\n");
    printf(COL_AMBER "  1 2 3    4 5 6" COL_RESET "\n");

    for (int i = BUSINESS_ROWS; i < TOTAL_ROWS; i++) {
        printf(COL_PURPLE "%c " COL_RESET, 'A' + i);
        for (int j = 0; j < 3; j++) {
            printf("%s%c%s ", map.grid[i][j] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][j], COL_RESET);
        }
        printf("   ");
        for (int j = 3; j < 6; j++) {
            printf("%s%c%s ", map.grid[i][j] == 'X' ? COL_SOFTRED : COL_GREEN, map.grid[i][j], COL_RESET);
        }
        printf("\n");
    }
}

void bookSeatInteractive(SeatMap &map) {
    char seat[8];
    if (!readValidatedString(COL_CYAN "Enter seat to book (e.g., A1, D4, E6): " COL_RESET,
                             seat, sizeof(seat), 0, 0)) {
        return;
    }
    toUpperStr(seat);

    int res = bookSeatCode(map, seat);
    if (res == -1) {
        printf(COL_RED "Invalid seat! Business: A1-D4, Economy: E1-T6.\n" COL_RESET);
    } else if (res == 0) {
        printf(COL_SOFTRED "Seat %s is already booked!\n" COL_RESET, seat);
    } else {
        printf(COL_GREEN "Seat %s booked successfully!\n" COL_RESET, seat);
    }
}

void cancelSeatInteractive(SeatMap &map) {
    char seat[8];
    if (!readValidatedString(COL_CYAN "Enter seat to cancel (e.g., A1, D4, E6): " COL_RESET,
                             seat, sizeof(seat), 0, 0)) {
        return;
    }
    toUpperStr(seat);

    int res = cancelSeatCode(map, seat);
    if (res == -1) {
        printf(COL_RED "Invalid seat! Business: A1-D4, Economy: E1-T6.\n" COL_RESET);
    } else if (res == 0) {
        printf(COL_YELLOW "Seat %s is already available!\n" COL_RESET, seat);
    } else {
        printf(COL_GREEN "Seat %s cancelled successfully!\n" COL_RESET, seat);
    }
}
