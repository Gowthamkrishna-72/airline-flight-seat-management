#include "flight.h"
#include "utils.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void safeCopy(char *dst, size_t dstSize, const char *src) {
    if (!dst || dstSize == 0) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    size_t len = strlen(src);
    if (len >= dstSize) len = dstSize - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static const char *statusColor(const char *status) {
    if (equalsIgnoreCase(status, "On Time")) {
        return COL_GREEN;
    }
    if (equalsIgnoreCase(status, "Cancelled")) {
        return COL_SOFTRED;
    }
    if (containsIgnoreCase(status, "Delayed")) {
        return COL_AMBER;
    }
    return COL_RESET;
}

// Reads one whole line of any length, without the line ending.
static bool readFileLine(FILE *fp, std::string &out) {
    out.clear();
    int c;
    bool any = false;
    while ((c = fgetc(fp)) != EOF) {
        any = true;
        if (c == '\n') break;
        out += (char)c;
    }
    while (!out.empty() && out[out.size() - 1] == '\r') out.erase(out.size() - 1);
    return any;
}

static bool parseFlightLine(const std::string &raw, FLIGHT &f) {
    std::vector<char> line(raw.begin(), raw.end());
    line.push_back('\0');

    // The 7th field takes the rest of the line
    char *fields[7] = {NULL};
    char *cursor = &line[0];
    for (int i = 0; i < 6; i++) {
        char *comma = strchr(cursor, ',');
        if (!comma) return false;
        *comma = '\0';
        fields[i] = cursor;
        cursor = comma + 1;
    }
    fields[6] = cursor;

    memset(&f, 0, sizeof(f));
    char *dst[7] = {f.flightID, f.origin, f.destination, f.scheduledate,
                    f.time, f.gate, f.status};
    const size_t sizes[7] = {sizeof(f.flightID), sizeof(f.origin),
                             sizeof(f.destination), sizeof(f.scheduledate),
                             sizeof(f.time), sizeof(f.gate), sizeof(f.status)};
    for (int i = 0; i < 7; i++) {
        trimWhitespace(fields[i]);
        if (strlen(fields[i]) >= sizes[i]) return false; // never truncate silently
        safeCopy(dst[i], sizes[i], fields[i]);
    }

    toUpperStr(f.flightID);
    toUpperStr(f.origin);
    toUpperStr(f.destination);
    toUpperStr(f.gate);
    return true;
}

int loadFlights(FlightDatabase &db, const char *filepath) {
    db = FlightDatabase();
    if (!filepath || filepath[0] == '\0') {
        return 0;
    }

    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        db.readFailed = (errno != ENOENT);
        return 0;
    }

    std::string line;
    int lineNum = 0;
    while (readFileLine(fp, line)) {
        lineNum++;
        if (line.empty()) {
            continue;
        }

        FLIGHT f;
        if (!parseFlightLine(line, f)) {
            fprintf(stderr, COL_AMBER "Warning: Skipping malformed line %d in %s\n" COL_RESET,
                    lineNum, filepath);
            db.rejectedLines.push_back(line);
            continue;
        }
        db.flights.push_back(f);
    }

    db.readFailed = ferror(fp) != 0;
    fclose(fp);
    return db.readFailed ? 0 : 1;
}

int saveFlights(const FlightDatabase &db, const char *filepath) {
    if (!filepath || filepath[0] == '\0') {
        return 0;
    }
    if (db.readFailed) {
        printf(COL_SOFTRED "ERROR: The flight file could not be read, so it will not be overwritten.\n" COL_RESET);
        return 0;
    }

    char tmpPath[512];
    snprintf(tmpPath, sizeof(tmpPath), "%s.tmp", filepath);

    FILE *fp = fopen(tmpPath, "w");
    if (fp == NULL) {
        printf(COL_SOFTRED "ERROR: Cannot open temporary file for writing.\n" COL_RESET);
        return 0;
    }

    for (size_t i = 0; i < db.flights.size(); i++) {
        FLIGHT f = db.flights[i];
        toUpperStr(f.flightID);
        toUpperStr(f.origin);
        toUpperStr(f.destination);
        toUpperStr(f.gate);

        if (fprintf(fp, "%s,%s,%s,%s,%s,%s,%s\n",
                    f.flightID,
                    f.origin,
                    f.destination,
                    f.scheduledate,
                    f.time,
                    f.gate,
                    f.status) < 0) {
            fclose(fp);
            remove(tmpPath);
            printf(COL_SOFTRED "ERROR: Failed while writing flight data.\n" COL_RESET);
            return 0;
        }
    }

    for (size_t i = 0; i < db.rejectedLines.size(); i++) {
        fprintf(fp, "%s\n", db.rejectedLines[i].c_str());
    }

    int writeFailed = ferror(fp);
    if (fclose(fp) != 0 || writeFailed) {
        remove(tmpPath);
        printf(COL_SOFTRED "ERROR: Failed to flush flight data to disk.\n" COL_RESET);
        return 0;
    }

    if (!replaceFile(tmpPath, filepath)) {
        printf(COL_SOFTRED "ERROR: Could not finalize saved flight file.\n" COL_RESET);
        return 0;
    }
    return 1;
}

static int persist(FlightDatabase &db, const char *filepath) {
    db.unsaved = !saveFlights(db, filepath);
    return !db.unsaved;
}

int findFlightIndex(const FlightDatabase &db, const char *flightID) {
    if (!flightID) return -1;
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (equalsIgnoreCase(db.flights[i].flightID, flightID)) {
            return (int)i;
        }
    }
    return -1;
}

int addFlightRecord(FlightDatabase &db, const FLIGHT &input) {
    FLIGHT f = input;
    trimWhitespace(f.flightID);
    trimWhitespace(f.origin);
    trimWhitespace(f.destination);
    trimWhitespace(f.scheduledate);
    trimWhitespace(f.time);
    trimWhitespace(f.gate);
    trimWhitespace(f.status);

    toUpperStr(f.flightID);
    toUpperStr(f.origin);
    toUpperStr(f.destination);
    toUpperStr(f.gate);

    if (!isValidFlightID(f.flightID) || !isValidCity(f.origin) ||
        !isValidCity(f.destination) || !isValidDate(f.scheduledate) ||
        !isValidTime(f.time) || !isValidGate(f.gate) ||
        !isValidStatus(f.status)) {
        return -1; // Validation error
    }

    if (findFlightIndex(db, f.flightID) >= 0) {
        return 0; // Duplicate
    }

    db.flights.push_back(f);
    return 1;
}

int deleteFlightRecord(FlightDatabase &db, const char *flightID) {
    int idx = findFlightIndex(db, flightID);
    if (idx < 0) {
        return 0;
    }
    db.flights.erase(db.flights.begin() + idx);
    return 1;
}

void drawTableSeparator() {
    printf(COL_HOTPINK "+----------+------------------------------+------------------------------+------------+-------+--------+--------------------------------+\n" COL_RESET);
}

void printFlightRow(const FLIGHT &f) {
    const char *sCol = statusColor(f.status);
    printf("| %-8s | %-28s | %-28s | %-10s | %-5s | %-6s | %s%-30s%s |\n",
           f.flightID,
           f.origin,
           f.destination,
           f.scheduledate,
           f.time,
           f.gate,
           sCol,
           f.status,
           COL_RESET);
}

static void printFlightTableHeader() {
    drawTableSeparator();
    printf(COL_HOTPINK "| " COL_RED "%-8s" COL_HOTPINK " | " COL_RED "%-28s" COL_HOTPINK " | " COL_RED "%-28s" COL_HOTPINK " | " COL_RED "%-10s" COL_HOTPINK " | " COL_RED "%-5s" COL_HOTPINK " | " COL_RED "%-6s" COL_HOTPINK " | " COL_RED "%-30s" COL_HOTPINK " |\n" COL_RESET,
           "ID", "Origin", "Destination", "Date", "Time", "Gate", "Status");
    drawTableSeparator();
}

void addFlightInteractive(FlightDatabase &db, const char *filepath) {
    clearScreen();
    printf(COL_SKYBLUE "==== ADD NEW FLIGHT ====\n\n" COL_RESET);

    FLIGHT f;
    memset(&f, 0, sizeof(f));

    while (1) {
        if (!readValidatedString(COL_AMBER "Enter Flight ID (e.g., AI999): " COL_RESET,
                                 f.flightID, sizeof(f.flightID), 0, 0)) {
            return;
        }
        toUpperStr(f.flightID);
        if (!isValidFlightID(f.flightID)) {
            printf(COL_RED "Invalid Flight ID. Use 2-9 alphanumeric characters.\n" COL_RESET);
            continue;
        }
        if (findFlightIndex(db, f.flightID) >= 0) {
            printf(COL_AMBER "Flight ID %s already exists!\n" COL_RESET, f.flightID);
            return;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter ORIGIN city: " COL_RESET,
                                 f.origin, sizeof(f.origin), 1, 0)) {
            return;
        }
        toUpperStr(f.origin);
        if (!isValidCity(f.origin)) {
            printf(COL_RED "Invalid city name.\n" COL_RESET);
            continue;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter DESTINATION city: " COL_RESET,
                                 f.destination, sizeof(f.destination), 1, 0)) {
            return;
        }
        toUpperStr(f.destination);
        if (!isValidCity(f.destination)) {
            printf(COL_RED "Invalid city name.\n" COL_RESET);
            continue;
        }
        if (equalsIgnoreCase(f.origin, f.destination)) {
            printf(COL_RED "Destination cannot be the same as Origin.\n" COL_RESET);
            continue;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter scheduled date (YYYY-MM-DD): " COL_RESET,
                                 f.scheduledate, sizeof(f.scheduledate), 0, 0)) {
            return;
        }
        if (!isValidDate(f.scheduledate)) {
            printf(COL_RED "Invalid date. Use YYYY-MM-DD (e.g., 2026-12-25).\n" COL_RESET);
            continue;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter schedule time (HH:MM, 24h): " COL_RESET,
                                 f.time, sizeof(f.time), 0, 0)) {
            return;
        }
        if (!isValidTime(f.time)) {
            printf(COL_RED "Invalid time. Use HH:MM in 24-hour format (00:00 - 23:59).\n" COL_RESET);
            continue;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter Gate (e.g., A1, D14): " COL_RESET,
                                 f.gate, sizeof(f.gate), 0, 0)) {
            return;
        }
        toUpperStr(f.gate);
        if (!isValidGate(f.gate)) {
            printf(COL_RED "Invalid Gate. Use 1-9 alphanumeric characters.\n" COL_RESET);
            continue;
        }
        break;
    }

    while (1) {
        if (!readValidatedString(COL_HOTPINK "Enter status (e.g., On Time, Delayed, Cancelled): " COL_RESET,
                                 f.status, sizeof(f.status), 1, 0)) {
            return;
        }
        if (!isValidStatus(f.status)) {
            printf(COL_RED "Invalid status.\n" COL_RESET);
            continue;
        }
        break;
    }

    if (addFlightRecord(db, f) == 1 && persist(db, filepath)) {
        printf(COL_MINTGREEN "\nFlight %s added successfully!\n" COL_RESET, f.flightID);
    } else {
        printf(COL_SOFTRED "\nFailed to add flight.\n" COL_RESET);
    }
}

void updateFlightInteractive(FlightDatabase &db, const char *filepath) {
    clearScreen();
    printf(COL_SKYBLUE "==== UPDATE FLIGHT ====\n\n" COL_RESET);

    char id[16];
    if (!readValidatedString(COL_AMBER "Enter Flight ID to update: " COL_RESET,
                             id, sizeof(id), 0, 0)) {
        return;
    }
    toUpperStr(id);

    int idx = findFlightIndex(db, id);
    if (idx < 0) {
        printf(COL_RED "Flight ID %s not found.\n" COL_RESET, id);
        return;
    }

    printf("\nCurrent Details:\n");
    printFlightTableHeader();
    printFlightRow(db.flights[idx]);
    drawTableSeparator();

    printf(COL_CYAN "\n1. Change Scheduled Date\n" COL_RESET);
    printf(COL_CYAN "2. Change Scheduled Time\n" COL_RESET);
    printf(COL_CYAN "3. Change Gate\n" COL_RESET);
    printf(COL_CYAN "4. Change Status\n" COL_RESET);
    printf(COL_CYAN "0. Cancel\n" COL_RESET);

    int ch = 0;
    if (!readInt(COL_YELLOW "Enter choice: " COL_RESET, &ch)) {
        return;
    }

    if (ch == 0) {
        printf(COL_GREY "Update cancelled.\n" COL_RESET);
        return;
    } else if (ch == 1) {
        char buf[20];
        if (!readValidatedString(COL_BLUE "Enter new Date (YYYY-MM-DD): " COL_RESET,
                                 buf, sizeof(buf), 0, 0)) return;
        if (!isValidDate(buf)) {
            printf(COL_RED "Invalid date format.\n" COL_RESET);
            return;
        }
        safeCopy(db.flights[idx].scheduledate, sizeof(db.flights[idx].scheduledate), buf);
    } else if (ch == 2) {
        char buf[20];
        if (!readValidatedString(COL_BLUE "Enter new Time (HH:MM): " COL_RESET,
                                 buf, sizeof(buf), 0, 0)) return;
        if (!isValidTime(buf)) {
            printf(COL_RED "Invalid time format.\n" COL_RESET);
            return;
        }
        safeCopy(db.flights[idx].time, sizeof(db.flights[idx].time), buf);
    } else if (ch == 3) {
        char buf[10];
        if (!readValidatedString(COL_BLUE "Enter new Gate: " COL_RESET,
                                 buf, sizeof(buf), 0, 0)) return;
        toUpperStr(buf);
        if (!isValidGate(buf)) {
            printf(COL_RED "Invalid gate.\n" COL_RESET);
            return;
        }
        safeCopy(db.flights[idx].gate, sizeof(db.flights[idx].gate), buf);
    } else if (ch == 4) {
        char buf[40];
        if (!readValidatedString(COL_BLUE "Enter new Status: " COL_RESET,
                                 buf, sizeof(buf), 1, 0)) return;
        if (!isValidStatus(buf)) {
            printf(COL_RED "Invalid status.\n" COL_RESET);
            return;
        }
        safeCopy(db.flights[idx].status, sizeof(db.flights[idx].status), buf);
    } else {
        printf(COL_RED "Invalid choice.\n" COL_RESET);
        return;
    }

    if (persist(db, filepath)) {
        printf(COL_GREEN "Flight %s updated successfully.\n" COL_RESET, id);
    }
}

void deleteFlightInteractive(FlightDatabase &db, const char *filepath) {
    clearScreen();
    printf(COL_SKYBLUE "==== DELETE FLIGHT ====\n\n" COL_RESET);

    char id[16];
    if (!readValidatedString(COL_AMBER "Enter Flight ID to delete: " COL_RESET,
                             id, sizeof(id), 0, 0)) {
        return;
    }
    toUpperStr(id);

    int idx = findFlightIndex(db, id);
    if (idx < 0) {
        printf(COL_RED "Flight ID %s not found.\n" COL_RESET, id);
        return;
    }

    printFlightTableHeader();
    printFlightRow(db.flights[idx]);
    drawTableSeparator();

    char confirm[10];
    if (!readValidatedString(COL_SOFTRED "\nAre you sure you want to delete this flight? (y/n): " COL_RESET,
                             confirm, sizeof(confirm), 0, 0)) {
        return;
    }
    if (tolower((unsigned char)confirm[0]) != 'y') {
        printf(COL_GREY "Deletion cancelled.\n" COL_RESET);
        return;
    }

    if (deleteFlightRecord(db, id) && persist(db, filepath)) {
        printf(COL_GREEN "Flight %s deleted successfully.\n" COL_RESET, id);
    }
}

void displayFlightsInteractive(const FlightDatabase &db) {
    clearScreen();
    printf(COL_YELLOW "======================================================================================================================================\n" COL_RESET);
    printf(COL_YELLOW "                                           REAL-TIME FLIGHT TRACKING - ALL FLIGHTS                                                    \n" COL_RESET);
    printf(COL_YELLOW "======================================================================================================================================\n" COL_RESET);

    if (db.flights.empty()) {
        printf(COL_SOFTRED "No flights available.\n" COL_RESET);
        return;
    }

    const size_t pageSize = 25;
    size_t total = db.flights.size();
    size_t offset = 0;

    while (offset < total) {
        size_t end = offset + pageSize;
        if (end > total) end = total;

        printFlightTableHeader();
        for (size_t i = offset; i < end; i++) {
            printFlightRow(db.flights[i]);
        }
        drawTableSeparator();

        printf(COL_YELLOW "\nShowing %lu-%lu of %lu flights.\n" COL_RESET,
               (unsigned long)(offset + 1), (unsigned long)end, (unsigned long)total);

        if (end >= total) {
            break;
        }

        char nav[16];
        printf(COL_CYAN "Press Enter for next page, or 'q' + Enter to stop: " COL_RESET);
        fflush(stdout);
        if (!readLine(nav, sizeof(nav)) || tolower((unsigned char)nav[0]) == 'q') {
            break;
        }
        offset = end;
        clearScreen();
    }
}

int countConnectingFlights(const FlightDatabase &db, const char *origin,
                           const char *destination, const char *date) {
    int foundCount = 0;
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (!equalsIgnoreCase(db.flights[i].origin, origin) ||
            strcmp(db.flights[i].scheduledate, date) != 0) {
            continue;
        }
        for (size_t j = 0; j < db.flights.size(); j++) {
            if (i == j) continue;
            if (strcmp(db.flights[j].scheduledate, date) != 0) continue;
            if (equalsIgnoreCase(db.flights[i].destination, db.flights[j].origin) &&
                equalsIgnoreCase(db.flights[j].destination, destination) &&
                strcmp(db.flights[j].time, db.flights[i].time) > 0) {
                foundCount++;
            }
        }
    }
    return foundCount;
}

void searchByRouteInteractive(const FlightDatabase &db) {
    clearScreen();
    printf(COL_SKYBLUE "==== SEARCH BY ROUTE ====\n\n" COL_RESET);

    char origin[30], dest[30];
    if (!readValidatedString(COL_YELLOW "Enter Origin city: " COL_RESET,
                             origin, sizeof(origin), 1, 0)) return;
    if (!readValidatedString(COL_YELLOW "Enter Destination city: " COL_RESET,
                             dest, sizeof(dest), 1, 0)) return;

    toUpperStr(origin);
    toUpperStr(dest);

    int foundDirect = 0;
    printf("\n" COL_HOTPINK "==================== FLIGHTS FROM %s TO %s ====================\n" COL_RESET,
           origin, dest);
    printFlightTableHeader();

    for (size_t i = 0; i < db.flights.size(); i++) {
        if (equalsIgnoreCase(db.flights[i].origin, origin) &&
            equalsIgnoreCase(db.flights[i].destination, dest)) {
            printFlightRow(db.flights[i]);
            foundDirect++;
        }
    }

    if (foundDirect > 0) {
        drawTableSeparator();
        printf(COL_GREEN "\n%d direct flight(s) found on this route.\n" COL_RESET, foundDirect);
        return;
    }

    drawTableSeparator();
    printf(COL_RED "\nNo direct flights found.\n" COL_RESET);
    printf(COL_YELLOW "\n=== SEARCHING FOR CONNECTING FLIGHTS ===\n" COL_RESET);

    char date[20];
    if (!readValidatedString("Enter the Date (YYYY-MM-DD): ", date, sizeof(date), 0, 0)) {
        return;
    }
    if (!isValidDate(date)) {
        printf(COL_RED "Invalid date format.\n" COL_RESET);
        return;
    }

    int foundConnect = 0;
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (!equalsIgnoreCase(db.flights[i].origin, origin) ||
            strcmp(db.flights[i].scheduledate, date) != 0) {
            continue;
        }
        for (size_t j = 0; j < db.flights.size(); j++) {
            if (i == j) continue;
            if (strcmp(db.flights[j].scheduledate, date) != 0) continue;

            if (equalsIgnoreCase(db.flights[i].destination, db.flights[j].origin) &&
                equalsIgnoreCase(db.flights[j].destination, dest) &&
                strcmp(db.flights[j].time, db.flights[i].time) > 0) {
                printf(COL_GREEN "\nConnection #%d Found:\n" COL_RESET, ++foundConnect);
                printf(COL_WHITEBOLD "  1st Flight: %s | %s -> %s | %s %s | Gate %s | %s\n" COL_RESET,
                       db.flights[i].flightID, db.flights[i].origin, db.flights[i].destination,
                       db.flights[i].scheduledate, db.flights[i].time,
                       db.flights[i].gate, db.flights[i].status);
                printf(COL_WHITEBOLD "  2nd Flight: %s | %s -> %s | %s %s | Gate %s | %s\n" COL_RESET,
                       db.flights[j].flightID, db.flights[j].origin, db.flights[j].destination,
                       db.flights[j].scheduledate, db.flights[j].time,
                       db.flights[j].gate, db.flights[j].status);
            }
        }
    }

    if (foundConnect == 0) {
        printf(COL_RED "No connecting flights available on %s.\n" COL_RESET, date);
    }
}

void searchByStatusInteractive(const FlightDatabase &db) {
    clearScreen();
    printf(COL_SKYBLUE "==== SEARCH BY STATUS ====\n\n" COL_RESET);

    char st[40];
    if (!readValidatedString(COL_AMBER "Enter Status to search (e.g., On Time, Delayed, Cancelled): " COL_RESET,
                             st, sizeof(st), 1, 0)) {
        return;
    }

    int found = 0;
    printFlightTableHeader();
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (containsIgnoreCase(db.flights[i].status, st)) {
            printFlightRow(db.flights[i]);
            found++;
        }
    }
    drawTableSeparator();

    if (found == 0) {
        printf(COL_RED "No flights matching status '%s'.\n" COL_RESET, st);
    } else {
        printf(COL_GREEN "\n%d flight(s) found.\n" COL_RESET, found);
    }
}

static void printAirportTableHeader(const char *col2Header) {
    printf(COL_HOTPINK "+----------+------------------------------+------------+-------+--------+--------------------------------+\n" COL_RESET);
    printf(COL_HOTPINK "| " COL_RED "%-8s" COL_HOTPINK " | " COL_RED "%-28s" COL_HOTPINK " | " COL_RED "%-10s" COL_HOTPINK " | " COL_RED "%-5s" COL_HOTPINK " | " COL_RED "%-6s" COL_HOTPINK " | " COL_RED "%-30s" COL_HOTPINK " |\n" COL_RESET,
           "ID", col2Header, "Date", "Time", "Gate", "Status");
    printf(COL_HOTPINK "+----------+------------------------------+------------+-------+--------+--------------------------------+\n" COL_RESET);
}

static void printAirportTableSeparator() {
    printf(COL_HOTPINK "+----------+------------------------------+------------+-------+--------+--------------------------------+\n" COL_RESET);
}

void searchByAirportInteractive(const FlightDatabase &db) {
    clearScreen();
    printf(COL_SKYBLUE "==== SEARCH BY AIRPORT ====\n\n" COL_RESET);

    char airport[30];
    if (!readValidatedString(COL_YELLOW "Enter Airport city: " COL_RESET,
                             airport, sizeof(airport), 1, 0)) {
        return;
    }
    toUpperStr(airport);

    int arrivals = 0, departures = 0;

    printf("\n" COL_HOTPINK "==================== ARRIVALS (%s) ====================\n" COL_RESET, airport);
    printAirportTableHeader("Origin");
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (equalsIgnoreCase(db.flights[i].destination, airport)) {
            const char *sCol = statusColor(db.flights[i].status);
            printf("| %-8s | %-28s | %-10s | %-5s | %-6s | %s%-30s%s |\n",
                   db.flights[i].flightID, db.flights[i].origin,
                   db.flights[i].scheduledate, db.flights[i].time,
                   db.flights[i].gate, sCol, db.flights[i].status, COL_RESET);
            arrivals++;
        }
    }
    printAirportTableSeparator();

    printf("\n" COL_HOTPINK "==================== DEPARTURES (%s) ====================\n" COL_RESET, airport);
    printAirportTableHeader("Destination");
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (equalsIgnoreCase(db.flights[i].origin, airport)) {
            const char *sCol = statusColor(db.flights[i].status);
            printf("| %-8s | %-28s | %-10s | %-5s | %-6s | %s%-30s%s |\n",
                   db.flights[i].flightID, db.flights[i].destination,
                   db.flights[i].scheduledate, db.flights[i].time,
                   db.flights[i].gate, sCol, db.flights[i].status, COL_RESET);
            departures++;
        }
    }
    printAirportTableSeparator();

    if (arrivals == 0 && departures == 0) {
        printf(COL_RED "\nNo flights found for airport city '%s'.\n" COL_RESET, airport);
    } else {
        printf(COL_YELLOW "\nTotal flights for %s: %d (%d arrivals, %d departures)\n" COL_RESET,
               airport, arrivals + departures, arrivals, departures);
    }
}

void searchByDateAndAirportInteractive(const FlightDatabase &db) {
    clearScreen();
    printf(COL_SKYBLUE "==== SEARCH BY DATE AND AIRPORT ====\n\n" COL_RESET);

    char date[20];
    if (!readValidatedString("Enter the Date (YYYY-MM-DD): ", date, sizeof(date), 0, 0)) {
        return;
    }
    if (!isValidDate(date)) {
        printf(COL_RED "Invalid date format.\n" COL_RESET);
        return;
    }

    char airport[30];
    if (!readValidatedString(COL_YELLOW "Enter Airport city: " COL_RESET,
                             airport, sizeof(airport), 1, 0)) {
        return;
    }
    toUpperStr(airport);

    int arrivals = 0, departures = 0;

    printf("\n" COL_YELLOW "==================== ARRIVALS on %s for %s ====================\n" COL_RESET,
           date, airport);
    printAirportTableHeader("Origin");
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (strcmp(db.flights[i].scheduledate, date) == 0 &&
            equalsIgnoreCase(db.flights[i].destination, airport)) {
            const char *sCol = statusColor(db.flights[i].status);
            printf("| %-8s | %-28s | %-10s | %-5s | %-6s | %s%-30s%s |\n",
                   db.flights[i].flightID, db.flights[i].origin,
                   db.flights[i].scheduledate, db.flights[i].time,
                   db.flights[i].gate, sCol, db.flights[i].status, COL_RESET);
            arrivals++;
        }
    }
    printAirportTableSeparator();

    printf("\n" COL_YELLOW "==================== DEPARTURES on %s for %s ====================\n" COL_RESET,
           date, airport);
    printAirportTableHeader("Destination");
    for (size_t i = 0; i < db.flights.size(); i++) {
        if (strcmp(db.flights[i].scheduledate, date) == 0 &&
            equalsIgnoreCase(db.flights[i].origin, airport)) {
            const char *sCol = statusColor(db.flights[i].status);
            printf("| %-8s | %-28s | %-10s | %-5s | %-6s | %s%-30s%s |\n",
                   db.flights[i].flightID, db.flights[i].destination,
                   db.flights[i].scheduledate, db.flights[i].time,
                   db.flights[i].gate, sCol, db.flights[i].status, COL_RESET);
            departures++;
        }
    }
    printAirportTableSeparator();

    if (arrivals == 0 && departures == 0) {
        printf(COL_RED "\nNo flights found for %s on %s.\n" COL_RESET, airport, date);
    } else {
        printf(COL_YELLOW "\nTotal flights on %s for %s: %d (%d arrivals, %d departures)\n" COL_RESET,
               date, airport, arrivals + departures, arrivals, departures);
    }
}
