#include "flight.h"
#include "seats.h"
#include "utils.h"

#include <stdio.h>

static void runFlightManagementMenu(FlightDatabase &db, const char *flightsPath) {
    while (1) {
        clearScreen();
        printf(COL_SKYBLUE "==== FLIGHT MANAGEMENT SYSTEM ====\n" COL_RESET);
        printf(COL_GREY "Loaded flights: %lu\n\n" COL_RESET, (unsigned long)db.flights.size());
        printf(COL_PURPLE "1. Add Flight\n" COL_RESET);
        printf(COL_PURPLE "2. Update Flight\n" COL_RESET);
        printf(COL_PURPLE "3. Delete Flight\n" COL_RESET);
        printf(COL_PURPLE "4. Display All Flights\n" COL_RESET);
        printf(COL_PURPLE "5. Search by Route\n" COL_RESET);
        printf(COL_PURPLE "6. Search by Status\n" COL_RESET);
        printf(COL_PURPLE "7. Search by Airport\n" COL_RESET);
        printf(COL_PURPLE "8. Search by Date and Airport\n" COL_RESET);
        printf(COL_PURPLE "9. Back to Main Menu\n" COL_RESET);

        int choice = 0;
        if (!readInt("\n" COL_GREEN "Enter choice: " COL_RESET, &choice)) {
            return;
        }

        switch (choice) {
            case 1:
                addFlightInteractive(db, flightsPath);
                pauseForUser();
                break;
            case 2:
                updateFlightInteractive(db, flightsPath);
                pauseForUser();
                break;
            case 3:
                deleteFlightInteractive(db, flightsPath);
                pauseForUser();
                break;
            case 4:
                displayFlightsInteractive(db);
                pauseForUser();
                break;
            case 5:
                searchByRouteInteractive(db);
                pauseForUser();
                break;
            case 6:
                searchByStatusInteractive(db);
                pauseForUser();
                break;
            case 7:
                searchByAirportInteractive(db);
                pauseForUser();
                break;
            case 8:
                searchByDateAndAirportInteractive(db);
                pauseForUser();
                break;
            case 9:
                // Every change is saved as it is made; only retry a failed save
                if (db.unsaved) {
                    db.unsaved = !saveFlights(db, flightsPath);
                }
                return;
            default:
                printf(COL_RED "Invalid choice! Please select 1-9.\n" COL_RESET);
                pauseForUser();
                break;
        }
    }
}

static void runSeatBookingMenu(const FlightDatabase &db, const char *seatsPath) {
    clearScreen();
    printf(COL_SKYBLUE "==== SEAT BOOKING SYSTEM ====\n\n" COL_RESET);

    char fid[16];
    if (!readValidatedString(COL_AMBER "Enter Flight ID to manage seats (e.g., AI6000, AI753): " COL_RESET,
                             fid, sizeof(fid), 0, 0)) {
        return;
    }
    toUpperStr(fid);

    int idx = findFlightIndex(db, fid);
    if (idx < 0) {
        printf(COL_RED "Flight %s not found in flight schedule!\n" COL_RESET, fid);
        pauseForUser();
        return;
    }

    SeatMap map;
    if (!loadSeats(map, fid, seatsPath)) {
        printf(COL_YELLOW "No existing seat layout for %s. Initializing fresh layout...\n" COL_RESET, fid);
        initSeats(map, fid);
    }

    int saveFailures = 0;
    while (1) {
        printf("\n" COL_SKYBLUE "==== SEAT MENU (%s: %s -> %s) ====\n" COL_RESET,
               fid, db.flights[idx].origin, db.flights[idx].destination);
        printf("1. Show Seats\n");
        printf("2. Book Seat\n");
        printf("3. Cancel Seat\n");
        printf("4. Save & Return to Main Menu\n");

        int choice = 0;
        if (!readInt("\n" COL_GREEN "Choice: " COL_RESET, &choice)) {
            saveSeats(map, seatsPath);
            return;
        }

        switch (choice) {
            case 1:
                showSeats(map);
                break;
            case 2:
                bookSeatInteractive(map);
                break;
            case 3:
                cancelSeatInteractive(map);
                break;
            case 4:
                if (saveSeats(map, seatsPath)) {
                    printf(COL_GREEN "Seat layout saved for Flight %s.\n" COL_RESET, fid);
                } else if (++saveFailures < 2) {
                    printf(COL_AMBER "Changes are NOT saved. Choose 4 again to retry.\n" COL_RESET);
                    break;
                } else {
                    printf(COL_SOFTRED "Leaving without saving seat changes.\n" COL_RESET);
                }
                pauseForUser();
                return;
            default:
                printf(COL_RED "Invalid choice! Please select 1-4.\n" COL_RESET);
                break;
        }
    }
}

int main() {
    initConsole();

    char flightsPath[512];
    char seatsPath[512];
    getDataFilePath("flights.txt", flightsPath, sizeof(flightsPath));
    getDataFilePath("all_flights.txt", seatsPath, sizeof(seatsPath));

    FlightDatabase db;
    if (!loadFlights(db, flightsPath)) {
        printf(COL_AMBER "Note: Could not load %s. Starting with an empty flight database.\n" COL_RESET,
               flightsPath);
        pauseForUser();
    }

    while (1) {
        clearScreen();
        printf(COL_SKYBLUE "=============================================\n" COL_RESET);
        printf(COL_WHITEBOLD "   AIRLINE FLIGHT & SEAT MANAGEMENT SYSTEM   \n" COL_RESET);
        printf(COL_SKYBLUE "=============================================\n" COL_RESET);
        printf(COL_GREY "Data source: %s (%lu flights)\n\n" COL_RESET, flightsPath, (unsigned long)db.flights.size());
        printf("1. Flight Management\n");
        printf("2. Seat Booking\n");
        printf("3. Exit\n");

        int choice = 0;
        if (!readInt("\n" COL_GREEN "Enter choice: " COL_RESET, &choice)) {
            break;
        }

        if (choice == 1) {
            runFlightManagementMenu(db, flightsPath);
        } else if (choice == 2) {
            runSeatBookingMenu(db, seatsPath);
        } else if (choice == 3) {
            printf(COL_MINTGREEN "\nThank you for using the Airline Management System. Goodbye!\n" COL_RESET);
            break;
        } else {
            printf(COL_RED "Invalid choice! Please select 1-3.\n" COL_RESET);
            pauseForUser();
        }
    }

    return 0;
}
