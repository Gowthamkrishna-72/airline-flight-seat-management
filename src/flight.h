#ifndef FLIGHT_H
#define FLIGHT_H

#include <stddef.h>
#include <string>
#include <utility>
#include <vector>

typedef struct {
    char flightID[10];
    char origin[30];
    char destination[30];
    char scheduledate[20];
    char time[20];
    char gate[10];
    char status[40];
} FLIGHT;

typedef struct {
    std::vector<FLIGHT> flights;
    // Lines that could not be parsed; written back unchanged on save
    std::vector<std::string> rejectedLines;
    bool readFailed = false; // file exists but was not fully read: never overwrite it
    bool unsaved = false;    // the last save attempt failed
} FlightDatabase;

// Core Persistence & Query Operations (testable without stdin)
int loadFlights(FlightDatabase &db, const char *filepath);
int saveFlights(const FlightDatabase &db, const char *filepath);
int findFlightIndex(const FlightDatabase &db, const char *flightID);
int addFlightRecord(FlightDatabase &db, const FLIGHT &f);
int deleteFlightRecord(FlightDatabase &db, const char *flightID);
// Same-day one-stop connections as (first leg, second leg) indexes
std::vector<std::pair<size_t, size_t> > findConnections(
    const FlightDatabase &db, const char *origin, const char *destination,
    const char *date);
int countConnectingFlights(const FlightDatabase &db, const char *origin,
                           const char *destination, const char *date);

// Display Helpers
void drawTableSeparator();
void printFlightRow(const FLIGHT &f);

// Interactive CLI Functions
void addFlightInteractive(FlightDatabase &db, const char *filepath);
void updateFlightInteractive(FlightDatabase &db, const char *filepath);
void deleteFlightInteractive(FlightDatabase &db, const char *filepath);
void displayFlightsInteractive(const FlightDatabase &db);
void searchByRouteInteractive(const FlightDatabase &db);
void searchByStatusInteractive(const FlightDatabase &db);
void searchByAirportInteractive(const FlightDatabase &db);
void searchByDateAndAirportInteractive(const FlightDatabase &db);

#endif // FLIGHT_H
