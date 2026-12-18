#ifndef SEATS_H
#define SEATS_H

#define BUSINESS_ROWS 4
#define ECONOMY_ROWS 16
#define TOTAL_ROWS 20
#define MAX_SEATS_PER_ROW 6

typedef struct {
    char flightID[16];
    char grid[TOTAL_ROWS][MAX_SEATS_PER_ROW];
} SeatMap;

// Core Operations (testable without stdin)
void initSeats(SeatMap &map, const char *flightID);
int parseSeatCode(const char *seat, int *rowIndexOut, int *colIndexOut);
int isValidSeatCode(const char *seat);
int loadSeats(SeatMap &map, const char *flightID, const char *filepath);
int saveSeats(const SeatMap &map, const char *filepath);
int bookSeatCode(SeatMap &map, const char *seat);
int cancelSeatCode(SeatMap &map, const char *seat);
void countAvailableSeats(const SeatMap &map, int *bizAvail, int *ecoAvail);

// Interactive CLI Functions
void showSeats(const SeatMap &map);
void bookSeatInteractive(SeatMap &map);
void cancelSeatInteractive(SeatMap &map);

#endif // SEATS_H
