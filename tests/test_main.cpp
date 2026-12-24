#include "../src/flight.h"
#include "../src/seats.h"
#include "../src/utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_testsRun = 0;
static int g_testsPassed = 0;

#define ASSERT_TRUE(expr)                                                     \
    do {                                                                      \
        g_testsRun++;                                                         \
        if (expr) {                                                           \
            g_testsPassed++;                                                  \
        } else {                                                              \
            fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, #expr); \
        }                                                                     \
    } while (0)

#define ASSERT_EQ(a, b) ASSERT_TRUE((a) == (b))
#define ASSERT_STREQ(a, b) ASSERT_TRUE(strcmp((a), (b)) == 0)

static void testValidation() {
    ASSERT_TRUE(isValidFlightID("AI753"));
    ASSERT_TRUE(isValidFlightID("6E204"));
    ASSERT_TRUE(!isValidFlightID("A"));
    ASSERT_TRUE(!isValidFlightID("AI 753"));
    ASSERT_TRUE(!isValidFlightID("AI,753"));

    ASSERT_TRUE(isValidDate("2026-06-25"));
    ASSERT_TRUE(isValidDate("2024-02-29"));  // Leap year
    ASSERT_TRUE(!isValidDate("2026-02-29")); // Non-leap year
    ASSERT_TRUE(!isValidDate("2026-13-01"));
    ASSERT_TRUE(!isValidDate("2026/06/25"));
    ASSERT_TRUE(!isValidDate("26-06-25"));

    ASSERT_TRUE(isValidTime("00:00"));
    ASSERT_TRUE(isValidTime("23:59"));
    ASSERT_TRUE(!isValidTime("24:00"));
    ASSERT_TRUE(!isValidTime("12:60"));
    ASSERT_TRUE(!isValidTime("9:30"));

    ASSERT_TRUE(isValidGate("D14"));
    ASSERT_TRUE(isValidGate("A1"));
    ASSERT_TRUE(!isValidGate(""));
    ASSERT_TRUE(!isValidGate("A 1"));

    ASSERT_TRUE(isValidCity("HYDERABAD"));
    ASSERT_TRUE(isValidCity("NEW DELHI"));
    ASSERT_TRUE(!isValidCity(""));
    ASSERT_TRUE(!isValidCity("DELHI,IN"));

    ASSERT_TRUE(isValidStatus("Delayed due to bad weather"));
    ASSERT_TRUE(!isValidStatus(""));
    ASSERT_TRUE(!isValidStatus("Delayed, weather"));

    ASSERT_TRUE(isValidSeatCode("A1"));
    ASSERT_TRUE(isValidSeatCode("d4"));
    ASSERT_TRUE(isValidSeatCode("E1"));
    ASSERT_TRUE(isValidSeatCode("T6"));
    ASSERT_TRUE(!isValidSeatCode("A5")); // Business only has 1-4
    ASSERT_TRUE(!isValidSeatCode("E7")); // Economy only has 1-6
    ASSERT_TRUE(!isValidSeatCode("U1")); // Rows A-T only
    ASSERT_TRUE(!isValidSeatCode("A0"));
}

static void testStringAndPathUtils() {
    char buf[32] = "  Hello World  ";
    trimWhitespace(buf);
    ASSERT_STREQ(buf, "Hello World");
    toUpperStr(buf);
    ASSERT_STREQ(buf, "HELLO WORLD");

    ASSERT_TRUE(equalsIgnoreCase("On Time", "on time"));
    ASSERT_TRUE(!equalsIgnoreCase("On Time", "Delayed"));
    ASSERT_TRUE(containsIgnoreCase("Delayed due to bad weather", "bad weather"));
    ASSERT_TRUE(!containsIgnoreCase("On Time", "Delayed"));

    char pathBuf[256];
    getDataFilePath("../secret.txt", pathBuf, sizeof(pathBuf));
    ASSERT_STREQ(pathBuf, "");
    getDataFilePath("dir/file.txt", pathBuf, sizeof(pathBuf));
    ASSERT_STREQ(pathBuf, "");
}

static void testFlightCrudAndSearch() {
    const char *tmpFile = "test_flights_tmp.txt";
    remove(tmpFile);

    FlightDatabase db;
    FLIGHT f1 = {"ai901", "Hyderabad", "Delhi", "2026-08-10", "09:00", "A1", "On Time"};
    FLIGHT f2 = {"AI902", "Delhi", "Mumbai", "2026-08-10", "12:30", "B2", "Delayed due to bad weather"};
    FLIGHT f3 = {"AI903", "Delhi", "Mumbai", "2026-08-10", "07:00", "B3", "On Time"}; // Earlier than f1!

    ASSERT_EQ(addFlightRecord(db, f1), 1);
    ASSERT_EQ(addFlightRecord(db, f1), 0); // Case-insensitive duplicate rejected
    ASSERT_EQ(addFlightRecord(db, f2), 1);
    ASSERT_EQ(addFlightRecord(db, f3), 1);

    FLIGHT bad = {"AI904", "A", "B", "2026-99-99", "09:00", "A1", "On Time"};
    ASSERT_EQ(addFlightRecord(db, bad), -1);

    ASSERT_EQ(findFlightIndex(db, "AI901"), 0);
    ASSERT_EQ(findFlightIndex(db, "ai902"), 1);
    ASSERT_EQ(findFlightIndex(db, "NOPE"), -1);

    // Only f1 -> f2 is valid connection (12:30 > 09:00); f1 -> f3 (07:00 < 09:00) is invalid!
    ASSERT_EQ(countConnectingFlights(db, "HYDERABAD", "MUMBAI", "2026-08-10"), 1);

    ASSERT_TRUE(saveFlights(db, tmpFile));

    FlightDatabase loaded;
    ASSERT_TRUE(loadFlights(loaded, tmpFile));
    ASSERT_EQ((int)loaded.flights.size(), 3);
    ASSERT_STREQ(loaded.flights[0].flightID, "AI901");
    ASSERT_STREQ(loaded.flights[1].status, "Delayed due to bad weather");

    ASSERT_TRUE(deleteFlightRecord(loaded, "ai902"));
    ASSERT_EQ((int)loaded.flights.size(), 2);
    ASSERT_TRUE(!deleteFlightRecord(loaded, "AI902"));

    remove(tmpFile);
}

static void testSeatBookingAndPrefixSafety() {
    const char *tmpSeats = "test_seats_tmp.txt";
    remove(tmpSeats);

    // Create AI420 first, then AI4 to verify #FLIGHT AI4 does NOT match #FLIGHT AI420
    SeatMap m420;
    initSeats(m420, "AI420");
    ASSERT_EQ(bookSeatCode(m420, "B3"), 1);
    ASSERT_EQ(bookSeatCode(m420, "B3"), 0); // Double booking rejected
    ASSERT_EQ(bookSeatCode(m420, "A5"), -1); // Invalid business seat
    ASSERT_TRUE(saveSeats(m420, tmpSeats));

    SeatMap m4;
    ASSERT_TRUE(!loadSeats(m4, "AI4", tmpSeats)); // Must NOT match AI420!
    int biz = 0, eco = 0;
    countAvailableSeats(m4, &biz, &eco);
    ASSERT_EQ(biz, 16);
    ASSERT_EQ(eco, 96);

    ASSERT_EQ(bookSeatCode(m4, "A1"), 1);
    ASSERT_EQ(bookSeatCode(m4, "T6"), 1);
    ASSERT_TRUE(saveSeats(m4, tmpSeats));

    SeatMap m4Reloaded;
    ASSERT_TRUE(loadSeats(m4Reloaded, "AI4", tmpSeats));
    countAvailableSeats(m4Reloaded, &biz, &eco);
    ASSERT_EQ(biz, 15);
    ASSERT_EQ(eco, 95);

    ASSERT_EQ(cancelSeatCode(m4Reloaded, "A1"), 1);
    ASSERT_EQ(cancelSeatCode(m4Reloaded, "A1"), 0); // Already available

    remove(tmpSeats);
}

static void testExistingProjectDataReadOnly() {
    FlightDatabase db;
    ASSERT_TRUE(loadFlights(db, "data/flights.txt"));
    ASSERT_EQ((int)db.flights.size(), 300);
    ASSERT_TRUE(findFlightIndex(db, "AI753") >= 0);

    SeatMap m420;
    ASSERT_TRUE(loadSeats(m420, "AI420", "data/all_flights.txt"));
    int biz = 0, eco = 0;
    countAvailableSeats(m420, &biz, &eco);
    ASSERT_EQ(biz, 15); // B3 is booked in data/all_flights.txt
    ASSERT_EQ(eco, 96);
}

static void writeText(const char *path, const char *text) {
    FILE *fp = fopen(path, "wb");
    if (fp) {
        fputs(text, fp);
        fclose(fp);
    }
}

static void testBadLinesSurviveSave() {
    const char *path = "test_bad_lines_tmp.txt";
    writeText(path, "AI1,A,B,2026-01-01,10:00,A1,On Time\n"
                    "BROKEN LINE\n"
                    "TOOLONGFLIGHTID,A,B,2026-01-01,10:00,A1,On Time\n");
    FlightDatabase db;
    ASSERT_TRUE(loadFlights(db, path));
    ASSERT_EQ((int)db.flights.size(), 1);
    ASSERT_EQ((int)db.rejectedLines.size(), 2);
    ASSERT_TRUE(saveFlights(db, path)); // overwrites an existing file

    FlightDatabase again;
    ASSERT_TRUE(loadFlights(again, path));
    ASSERT_EQ((int)again.flights.size(), 1);
    ASSERT_TRUE(again.rejectedLines == db.rejectedLines);
    remove(path);

    db.readFailed = true;
    ASSERT_TRUE(!saveFlights(db, path));
}

static void testDamagedSeatFile() {
    const char *path = "test_damaged_seats_tmp.txt";
    SeatMap mine, other;
    initSeats(mine, "NEW1");
    bookSeatCode(mine, "A2");

    // No newline after the last "#END"
    writeText(path, "#FLIGHT OLD1\nA X _ _ _\n#END");
    ASSERT_TRUE(saveSeats(mine, path));
    ASSERT_TRUE(loadSeats(other, "NEW1", path));
    ASSERT_TRUE(loadSeats(other, "OLD1", path));

    // Missing "#END" must not leak into, or delete, the next flight
    writeText(path, "#FLIGHT NEW1\nA _ _ _ _\n#FLIGHT OLD2\nA X _ _ _\n#END\n");
    ASSERT_TRUE(loadSeats(other, "NEW1", path));
    ASSERT_EQ(other.grid[0][0], '_');
    ASSERT_TRUE(saveSeats(mine, path));
    ASSERT_TRUE(loadSeats(other, "OLD2", path));
    ASSERT_EQ(other.grid[0][0], 'X');
    remove(path);
}

// Feeds text to stdin; call last, because it replaces stdin
static void testConsoleInputLimits() {
    const char *path = "test_input_tmp.txt";
    writeText(path, "4294967299\n7\nABCDEFGHIJKLM\nAI1\n");
    ASSERT_TRUE(freopen(path, "r", stdin) != NULL);

    int value = 0;
    ASSERT_TRUE(readInt(NULL, &value));
    ASSERT_EQ(value, 7); // the out-of-range number is rejected

    char id[10];
    ASSERT_TRUE(readValidatedString(NULL, id, sizeof(id), 0, 0));
    ASSERT_STREQ(id, "AI1"); // the over-long ID is rejected, not truncated
    ASSERT_TRUE(!readValidatedString(NULL, id, sizeof(id), 0, 0));
    remove(path);
}

static void testSameCityRejected() {
    FlightDatabase db;
    FLIGHT f = {"AI1", "Goa", "goa", "2026-08-10", "09:00", "A1", "On Time"};
    ASSERT_EQ(addFlightRecord(db, f), -1);
}

int main() {
    testValidation();
    testStringAndPathUtils();
    testFlightCrudAndSearch();
    testSeatBookingAndPrefixSafety();
    testExistingProjectDataReadOnly();
    testBadLinesSurviveSave();
    testDamagedSeatFile();
    testSameCityRejected();
    testConsoleInputLimits();

    printf("========================================\n");
    printf("Tests passed: %d / %d\n", g_testsPassed, g_testsRun);
    printf("========================================\n");

    return (g_testsPassed == g_testsRun) ? 0 : 1;
}
