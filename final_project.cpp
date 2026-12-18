#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXX 350
#define BUSINESS_ROWS 4
#define ECONOMY_ROWS 16
#define TOTAL_ROWS 20

//
// =================== COLORS ===================
//
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define HOTPINK "\033[1;35m"
#define CYAN    "\033[1;36m"

#define SKYBLUE     "\033[1;38;2;0;170;255m"     
#define PURPLE      "\033[1;38;2;180;0;255m"     
#define AMBER       "\033[1;38;2;255;200;0m"     
#define MINTGREEN   "\033[1;38;2;0;255;120m"     
#define SOFTRED     "\033[1;38;2;255;80;80m"     
#define WHITEBOLD   "\033[1;97m"                 
#define GREY        "\033[0;38;2;150;150;150m"   

#define RESET   "\033[0m"

//
// =================== FLIGHT STRUCT ===================
//
typedef struct 
{
    char flightID[10];
    char origin[30];
    char destination[30];
    char scheduledate[20];
    char time[20];
    char gate[10];
    char status[40];
} FLIGHT;

FLIGHT flights[MAXX];
int flightcount = 0;

//
// =================== SEAT STRUCT ===================
//
char seats[TOTAL_ROWS][6];

//
// =================== UTILITY ===================
//


    //
    // CLEAR SCREEN
    //
    void clearscreen()
    {
        system("cls");
    }

    //
    // TO UPPER
    //
    void toUpper(char *s)
    {
        for (int i = 0; s[i]; i++)
        {
            s[i] = toupper(s[i]);
        }
    }

    //
    // DRAW TABLE SEPARATOR (for 7-column tables)
    //
    void draw_table_separator()
    {
        printf(HOTPINK "+----------+------------------------------+------------------------------+--------------------+------------+----------+--------------------------------+\n" RESET);
    }

    //
    // CONVERTING TEXT TO NUMBER
    //
    int extractNumber(char seat[])
    {
        int num = 0;

        for (int i = 1; seat[i] != '\0'; i++)
        {
            if (seat[i] < '0' || seat[i] > '9')
                return -1; // invalid

            num = num * 10 + (seat[i] - '0');
        }

        return num;
    }

    //
    //  CHECKING SEAT VALIDITY
    //
    int isValidSeat(char seat[])
    {
        if (strlen(seat) < 2 || strlen(seat) > 3)
            return 0;

        char rowLetter = toupper(seat[0]);

        if (rowLetter < 'A' || rowLetter > 'T')
            return 0;

        int rowIndex = rowLetter - 'A';

        int num = extractNumber(seat);

        // Business class seats (1–4)
        if (num < 1)
            return 0;

        if (rowIndex < BUSINESS_ROWS)
        {
            if (num > 4) return 0;
        }
        else
        {
            if (num > 6) return 0;
        }

        return 1;
    }

//
// =================== FLIGHT FUNCTIONS ===================
//

    //
    // LOAD DATA FROM FILE
    //
    void loadflight()
    {
        FILE *fp = fopen("flights.txt", "r");
        if (fp == NULL)
        {
            printf(SOFTRED "ERROR: Could not open file\n" RESET);
            return;
        }

        flightcount = 0;

        while (fscanf(fp, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]\n",
                    flights[flightcount].flightID,
                    flights[flightcount].origin,
                    flights[flightcount].destination,
                    flights[flightcount].scheduledate,
                    flights[flightcount].time,
                    flights[flightcount].gate,
                    flights[flightcount].status) == 7)
        {
            flightcount++;
        }

        fclose(fp);
    }

    //
    //   SAVE DATA To FILE 
    //
    void saveFlights()
    {
        FILE *fp = fopen("flights.txt", "w");
        if (fp == NULL)
        {
            printf(SOFTRED "ERROR: Cannot write file\n" RESET);
            return;
        }

        for (int i = 0; i < flightcount; i++)
        {
            toUpper(flights[i].flightID);
            toUpper(flights[i].origin);
            toUpper(flights[i].destination);
            toUpper(flights[i].gate);

            fprintf(fp, "%s,%s,%s,%s,%s,%s,%s\n",
                    flights[i].flightID,
                    flights[i].origin,
                    flights[i].destination,
                    flights[i].scheduledate,
                    flights[i].time,
                    flights[i].gate,
                    flights[i].status);
        }

        fclose(fp);
    }

    //
    //  ADD NEW FLIGHT
    //
    void addFlight()
    {
        clearscreen();

        if (flightcount >= MAXX)
        {
            printf(SOFTRED "Storage Full!\n" RESET);
            return;
        }

        FLIGHT f;

        printf(AMBER "Enter Flight ID: " RESET);
        scanf("%s", f.flightID);

        // DUPLICATE CHECK
        for (int i = 0; i < flightcount; i++)
        {
            if (strcmp(flights[i].flightID, f.flightID) == 0)
            {
                printf(MINTGREEN "Flight ID already exists!\n" RESET);
                return;
            }
        }

        printf(HOTPINK "Enter ORIGIN city: "  RESET);
        scanf(" %29[^\n]", f.origin);

        printf(HOTPINK "Enter DESTINATION city: " RESET);
        scanf(" %29[^\n]", f.destination);

        printf(HOTPINK "Enter scheduled date (YYYY-MM-DD): " RESET);
        scanf(" %19[^\n]", f.scheduledate);

        printf(HOTPINK "Enter schedule time (HH:MM): " RESET);
        scanf(" %19[^\n]", f.time);;

        printf(HOTPINK  "Enter Gate: " RESET);
        scanf(" %9[^\n]",  f.gate);

        printf(HOTPINK "Enter status (): " RESET);
        scanf(" %19[^\n]", f.status);

        flights[flightcount++] = f;

        saveFlights(); // FILE UPDATE

        printf(MINTGREEN "Flight added Successfully!\n" RESET);
    }

    //
    //  DISPLAY ALL FLIGHTS
    //
    void displayFlights()
    {
        clearscreen();
        printf(YELLOW "======================================================================================================================================\n" RESET);
        printf(YELLOW "                                                    REAL-TIME FLIGHT TRACKING - ALL FLIGHTS                                                \n" RESET);
        printf(YELLOW "======================================================================================================================================\n" RESET);


        if (flightcount == 0)
        {
            printf(SOFTRED "NO Flights available.\n" RESET);
            return;
        }

        draw_table_separator();
        
        printf(HOTPINK "| " RED "%-8s" HOTPINK " | " RED "%-28s" HOTPINK " | " RED "%-28s" HOTPINK " | " RED "%-18s" HOTPINK " | " RED "%-10s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-30s " HOTPINK "|" RESET " \n", 
            "ID", "Origin", "Destination", "Date", "Time", "Gate", "Status");
        
        draw_table_separator();

        for (int i = 0; i < flightcount; i++)
        {
            printf("| %-8s | %-28s | %-28s | %-18s | %-10s | %-8s | %-30s |\n",
                flights[i].flightID,
                flights[i].origin,
                flights[i].destination,
                flights[i].scheduledate,
                flights[i].time,
                flights[i].gate,
                flights[i].status);
        }
        
        draw_table_separator();
        
        printf(YELLOW "\nTotal flights: %d\n\n" RESET, flightcount);

    }

    //
    //  UPDATE FLIGHT
    //
    void updateFlight()
    {
        clearscreen();

        char id[10];
        printf(AMBER "Enter Flight ID to update: " RESET);
        scanf("%s", id);

        char id_copy[40];
        strcpy(id_copy, id);
        toUpper(id_copy);

        for (int i = 0; i < flightcount; i++)
        {
            if (strcmp(flights[i].flightID, id_copy) == 0)
            {
                printf(CYAN "1. Change scheduled Date\n" RESET);
                printf(CYAN "2. Change schedule Time\n" RESET);
                printf(CYAN "3. Change Gate\n" RESET);
                printf(CYAN "4. Change status\n" RESET);
                printf(YELLOW "Enter choice: " RESET);

                int ch;
                scanf("%d", &ch);

                if (ch == 1)
                {
                    printf(BLUE "Enter new schedule Date: " RESET);
                    scanf("%s", flights[i].scheduledate);
                }
                else if (ch == 2)
                {
                    printf(BLUE "Enter new schedule Time: " RESET);
                    scanf("%s", flights[i].time);
                }
                else if (ch == 3)
                {
                    printf(BLUE "Enter new Gate: " RESET);
                    scanf("%s", flights[i].gate);
                }
                else if (ch == 4)
                {
                    printf(BLUE "Enter new status: " RESET);
                    scanf("%s", flights[i].status);
                }
                else
                {
                    printf(RED "Invalid choice.\n" RESET);
                    return;
                }

                saveFlights(); // FILE UPDATE

                printf(GREEN "Flight updated.\n" RESET);
                return;
            }
        }

        printf(RED "Flight ID not found.\n" RESET);
    }

    //
    // DELETE FLIGHT
    //
    void deleteFlight()
    {
        clearscreen();

        char id[10];
        printf(AMBER "Enter Flight ID to delete: " RESET);
        scanf("%s", id);

        
        char id_copy[40];
        strcpy(id_copy, id);
        toUpper(id_copy);



        for (int i = 0; i < flightcount; i++)
        {
            if (strcmp(flights[i].flightID, id_copy) == 0)
            {
                //
                for (int j = i; j < flightcount - 1; j++)
                {
                    flights[j] = flights[j + 1];
                }

                flightcount--;

                saveFlights();

                printf(GREEN "Flight Deleted.\n" RESET);
                return;
            }
        }

        printf(RED "Flight ID not found.\n" RESET);
    }



    //
    //  SEARCH BY ROUTE
    //
    void searchByRoute()
    {
        clearscreen();

        char o[30], d[30];

        printf(YELLOW "Enter Origin: " RESET);
        scanf("%s", o);

        printf(YELLOW "Enter Destination: " RESET);
        scanf("%s", d);

        char o_copy[40];
        strcpy(o_copy, o);
        toUpper(o_copy);

        char d_copy[40];
        strcpy(d_copy, d);
        toUpper(d_copy);

        int found_direct = 0;

        printf("\n" HOTPINK "==================== FLIGHTS FROM %s TO %s ====================\n" RESET, o_copy, d_copy);
        
        draw_table_separator();
        
        printf(HOTPINK "| " RED "%-8s" HOTPINK " | " RED "%-28s" HOTPINK " | " RED "%-28s" HOTPINK " | " RED "%-18s" HOTPINK " | " RED "%-10s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-30s " HOTPINK "|" RESET " \n", 
            "ID", "Origin", "Destination", "Date", "Time", "Gate", "Status");
        
        draw_table_separator();
        
        for (int i = 0; i < flightcount; i++)
        {
            char origin_copy[40];
            strcpy(origin_copy,flights[i].origin );
            toUpper(origin_copy);
            
            char destination_copy[40];
            strcpy(destination_copy,flights[i].destination);
            toUpper(destination_copy);

            if (strcmp(origin_copy, o_copy) == 0 &&
                strcmp(destination_copy, d_copy) == 0)
            {
                // 
                printf("| %-8s | %-28s | %-28s | %-18s | %-10s | %-8s | %-30s |\n",
                    flights[i].flightID,
                    flights[i].origin,
                    flights[i].destination,
                    flights[i].scheduledate,
                    flights[i].time,
                    flights[i].gate,
                    flights[i].status);

                found_direct++;
            }
        }

        if (found_direct > 0) 
        {
            draw_table_separator();
            printf(GREEN "\n%d flights found on this route.\n" RESET, found_direct);
        }
        
        else
        {
            printf(RED "\nNo Direct flights found.\n" RESET);
        }
        


        if (found_direct==0)
        {
            printf(YELLOW "\n=== SEARCHING FOR CONNECTING FLIGHTS ===\n" RESET);

            int found_connect = 0;

            char date[20];

            printf("Enter the Date (YYYY-MM-DD) :");
            scanf(" %19[^\n]", date);
            //
            for (int i = 0; i < flightcount;i++)
            {
                if(strcmp(flights[i].scheduledate ,date ) == 0) 
                {
                    found_connect = 2;
                }
            }

            if (found_connect==0)
            {
                printf(RED "NO FLIGHTS AVAILABLE IN THAT DATE .\n" RESET);
                
            }

            // CONNECTING FLIGHT SEARCH
            if (found_connect == 2)
            {
                for (int i = 0; i < flightcount; i++)
                {
                    char org1[40];
                    strcpy(org1, flights[i].origin);
                    toUpper(org1);

                    char dst1[40];
                    strcpy(dst1, flights[i].destination);
                    toUpper(dst1);

                    if (strcmp(org1, o_copy) != 0)
                    {
                        continue;
                    }

                    for (int j = 0; j < flightcount; j++)
                    {
                        if (i == j)
                        {
                            continue;
                        } 

                        char org2[40];
                        strcpy(org2, flights[j].origin);
                        toUpper(org2);

                        char dst2[40];
                        strcpy(dst2, flights[j].destination);
                        toUpper(dst2);

                        if( (strcmp(flights[i].scheduledate ,date)==0) &&  (strcmp(flights[j].scheduledate ,date)==0)  )               
                        {            
                            //
                            //
                            if (strcmp(dst1, org2) == 0 && strcmp(dst2, d_copy) == 0)
                            {
                                
                                printf(GREEN "\nConnection Found:\n" RESET);

                                printf(WHITEBOLD" 1st Flight: %s | %s -> %s | %s %s Gate %s | %s\n" RESET,
                                    flights[i].flightID,
                                    flights[i].origin,
                                    flights[i].destination,
                                    flights[i].scheduledate,
                                    flights[i].time,
                                    flights[i].gate,
                                    flights[i].status);

                                printf(WHITEBOLD " 2nd Flight: %s | %s -> %s | %s %s Gate %s | %s\n" RESET,
                                    flights[j].flightID,
                                    flights[j].origin,
                                    flights[j].destination,
                                    flights[j].scheduledate,
                                    flights[j].time,
                                    flights[j].gate,
                                    flights[j].status);

                                found_connect = 1;
                            }
                        }
                    }
                }
            }
            
        }

        

        
    }

    //
    //  SEARCH BY STATUS
    //
    void searchByStatus()
    {
        clearscreen();

        char st[40];

        printf(AMBER "Enter Status to search: " RESET);
        scanf(" %19[^\n]", st);

        int found = 0;

        char st_copy[40];
        strcpy(st_copy, st);
        toUpper(st_copy);
        
        printf("\n" HOTPINK "-------------------------------------------------------------------------------------\n" RESET);
        printf(HOTPINK "| " RED "%-15s" HOTPINK " | " RED "%-30s" HOTPINK " | " RED "%-30s" HOTPINK " |\n" RESET, 
            "FLIGHT ID", "ORIGIN", "DESTINATION");
        printf(HOTPINK "-------------------------------------------------------------------------------------\n" RESET);

        for ( int i = 0; i < flightcount; i++)
        {
            char status_copy[40];

            strcpy(status_copy, flights[i].status);
            toUpper(status_copy);
            if (strcasecmp( status_copy, st_copy) == 0)
            {
                printf("| %-15s | %-30s | %-30s |\n",
                    flights[i].flightID,
                    flights[i].origin,
                    flights[i].destination);

                found = 1;
            }
        }
        
        printf(HOTPINK "-------------------------------------------------------------------------------------\n" RESET);

        if (!found)
        {
            printf(RED "No flights with this status.\n" RESET);
        }
    }
    //
    // SEARCH BY AIRPORT
    //
    void searchByAirport()
    {
        clearscreen();

        char Airport[30];

        printf(YELLOW "Enter Airport city : " RESET);
        scanf(" %29[^\n]", Airport);

        int found = 0;

        char Airport_copy[30];

        strcpy(Airport_copy, Airport);
        toUpper(Airport_copy);
        

        for ( int i = 0; i < flightcount; i++)
        {
            toUpper(flights[i].origin);
            toUpper(flights[i].destination);        
            if (strcmp(flights[i].origin ,Airport_copy ) == 0 ||
                strcmp(flights[i].destination, Airport_copy) == 0)

            {
                found++;
            }
        }

        if (!found)
        {
            printf(RED "No Airports found with that city name.\n" RESET);
        }

        if(found>0)
        {
            
            
            printf("\n" HOTPINK "==================== ARRIVALS ====================\n" RESET "");

            printf(HOTPINK "+----------+---------------+---------------+----------+----------+---------------------------------+\n" RESET); // Separator Line
            printf(HOTPINK "|" RED " %-8s | %-13s | %-13s | %-8s | %-8s | %-30s "  HOTPINK " |\n" RESET,
                    "ID", "Origin", "Date", "Time", "Gate", "Status"); // Labels preserved
            printf(HOTPINK "+----------+---------------+---------------+----------+----------+---------------------------------+\n" RESET); // Separator Line

            for (int i = 0; i < flightcount;i++)
            {        
                char destination_copy[40];
                strcpy(destination_copy,flights[i].destination);
                toUpper(destination_copy);

                if(strcmp(destination_copy, Airport_copy) == 0)
                {
                    printf("| %-8s | %-13s | %-13s | %-8s | %-8s | %-30s " " |\n",
                        flights[i].flightID,
                        flights[i].origin,
                        flights[i].scheduledate,
                        flights[i].time,
                        flights[i].gate,
                        flights[i].status);

                }
                
            }

            printf(HOTPINK "+----------+---------------+---------------+----------+----------+---------------------------------+\n" RESET); // Separator Line

            printf("\n" HOTPINK "==================== DEPATURES ====================\n" RESET "");

            printf(HOTPINK "+----------+---------------+---------------+----------+----------+--------------------------------+\n" RESET); // Separator Line
            printf(HOTPINK "|" RED " %-8s | %-13s | %-13s | %-8s | %-8s | %-30s " HOTPINK "|\n" RESET,
                    "ID", "Destination", "Date", "Time", "Gate", "Status"); 
            printf(HOTPINK "+----------+---------------+---------------+----------+----------+--------------------------------+\n" RESET); // Separator Line
            
            for (int i = 0; i < flightcount;i++)
            {
                
                char origin_copy[40];
                strcpy(origin_copy,flights[i].origin );
                toUpper(origin_copy);

                if(strcmp(origin_copy, Airport_copy) == 0)
                {
                    printf("| %-8s | %-13s | %-13s | %-8s | %-8s | %-30s " "|\n",
                        flights[i].flightID,
                        flights[i].destination,
                        flights[i].scheduledate,
                        flights[i].time,
                        flights[i].gate,
                        flights[i].status);
                }

            }

            printf(HOTPINK "+----------+---------------+---------------+----------+----------+--------------------------------+\n" RESET); // Separator Line

            printf("TOTAL NUMBER OF FLIGHTS ARRIVING AND DEPATURING THROUGH THE AIRPORT %s IS %d", Airport_copy,found);
        }
    }

    //
    // SEARCH BY DATE
    //
    void searchByDateandAirport()
    {
        clearscreen();

        int found = 0;

        char date[20];

        printf("Enter the Date (YYYY-MM-DD) :");
        scanf(" %19[^\n]", date);

        for (int i = 0; i < flightcount;i++)
        {
            if(strcmp(flights[i].scheduledate ,date ) == 0)
            {
                found = 1;
            }
        }

        if (found==0)
        {
            printf(RED "NO FLIGHTS AVAILABLE ON THAT DATE .\n" RESET);
            return;
        }

        if (found==1)
        {
            char Airport[30];

            printf(YELLOW "Enter Airport city : " RESET);
            scanf(" %29[^\n]", Airport);

            int found_ = 0;

            char Airport_copy[30];

            strcpy(Airport_copy, Airport);
            toUpper(Airport_copy);

            for ( int i = 0; i < flightcount; i++)
            {
                    
                if (strcasecmp(flights[i].origin ,Airport_copy ) == 0 ||
                        strcasecmp(flights[i].destination, Airport_copy) == 0)
                {
                    found_=2;
                }
            }

            if (!found_)
            {
                printf(RED "No Airports found with that city name.\n" RESET);
            }

            if(found_ ==2)
            {
                
                printf("\n" YELLOW "==================== ARRIVALS on %s for %s ====================\n" RESET, date, Airport_copy);

                // --- 6 Column Header for Arrivals ---
                printf(HOTPINK "------------------------------------------------------------------------------------------\n" RESET);
                printf(HOTPINK "| " RED "%-10s" HOTPINK " | " RED "%-15s" HOTPINK " | " RED "%-15s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-15s" HOTPINK " |\n" RESET, 
                    "ID", "Origin", "Date", "Time", "Gate", "Status");
                printf(HOTPINK "------------------------------------------------------------------------------------------\n" RESET);
                for (int i = 0; i < flightcount ;i++)
                {        
                    char destination_copy[40];
                    strcpy(destination_copy,flights[i].destination);
                    toUpper(destination_copy);

                    if(strcmp(destination_copy, Airport_copy) == 0)
                    {
                        if(strcmp(flights[i].scheduledate,date)==0)
                        {
                            
                            printf("%-10s %-15s %-15s %-8s %-8s %-15s\n",
                                flights[i].flightID,
                                flights[i].origin,
                                flights[i].scheduledate,
                                flights[i].time,
                                flights[i].gate,
                                flights[i].status);
                        }
                    }
                
                }

                printf(HOTPINK "----------------------------------------------------------------------------------------------------\n" RESET);
                
                printf("\n" YELLOW "==================== DEPATURES ====================\n" RESET "");

                printf(HOTPINK "------------------------------------------------------------------------------------\n" RESET);

                printf(HOTPINK "| " RED "%-10s" HOTPINK " | " RED "%-15s" HOTPINK " | " RED "%-15s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-8s" HOTPINK " | " RED "%-15s" HOTPINK " |\n" RESET, 
                    "ID", "Destination", "Date", "Time", "Gate", "Status");
                printf(HOTPINK "------------------------------------------------------------------------------------\n" RESET);        
            
                for (int i = 0; i < flightcount;i++)
                {
                
                    char origin_copy[40];
                    strcpy(origin_copy,flights[i].origin );
                    toUpper(origin_copy);

                    if(strcmp(origin_copy, Airport_copy) == 0)
                    {
                        if(strcmp(flights[i].scheduledate,date)==0)
                        {
                            printf("%-10s %-15s %-15s %-8s %-8s %-15s\n",
                                flights[i].flightID,
                                flights[i].destination,
                                flights[i].scheduledate,
                                flights[i].time,
                                flights[i].gate,
                                flights[i].status);
                        }
                    }

                }

                printf(HOTPINK "-----------------------------------------------------------------------------------------\n" RESET);
            }


        }
    }



//
// =================== SEAT FUNCTIONS ===================
//

    //
    // INITIALING SEATS 
    //
    void initSeats()
    {
        for (int i = 0; i < TOTAL_ROWS; i++)
        {
            for (int j = 0; j < 6; j++)
                seats[i][j] = '_';   // _ = available
        }
    }

    //
    // LOAD SEAT LAYOUT FOR A GIVEN FLIGHT
    //
    int loadSeats(char flightID[])
    {
        FILE *f = fopen("all_flights.txt", "r");
        if (!f)
        {
            return 0;
        }
        

        char line[200];
        char section[50];

        sprintf(section, "#FLIGHT %s", flightID);

        int found = 0;
        int row = 0;

        while (fgets(line, sizeof(line), f))
        {
            if (strncmp(line, section, strlen(section)) == 0)
            {
                found = 1;
                initSeats(); 
                continue;
            }

            if (found && line[0] >= 'A' && line[0] <= 'T')
            {
                int r = line[0] - 'A';
                int c = 0, idx = 2;

                while (line[idx] != '\n' && c < 6)
                {
                    if (line[idx] == 'X' || line[idx] == '_')
                        seats[r][c++] = line[idx];
                    idx++;
                }
            }

            if (found && strstr(line, "#END"))
                break;
        }

        fclose(f);
        return found;
    }
      

    //
    // SAVE/UPDATE FLIGHT SEAT LAYOUT
    //
    void saveSeats(char flightID[])
    {
        FILE *f1 = fopen("all_flights.txt", "r");
        FILE *f2 = fopen("temp.txt", "w");

        char line[200];
        char section[50];
        sprintf(section, "#FLIGHT %s", flightID);

        int skip = 0, found = 0;

        if (f1)
        {
            while (fgets(line, sizeof(line), f1))
            {
                if (strncmp(line, section, strlen(section)) == 0)
                {
                    skip = 1;
                    found = 1;
                    continue;
                }
                if (skip && strstr(line, "#END"))
                {
                    skip = 0;
                    continue;
                }
                if (!skip)
                    fputs(line, f2);
            }
            fclose(f1);
        }

        fprintf(f2, "#FLIGHT %s\n", flightID);

        for (int r = 0; r < TOTAL_ROWS; r++)
        {
            fprintf(f2, "%c ", 'A' + r);
            for (int c = 0; c < (r < BUSINESS_ROWS ? 4 : 6); c++)
                fprintf(f2, "%c ", seats[r][c]);
            fprintf(f2, "\n");
        }

        fprintf(f2, "#END\n");

        fclose(f2);

        remove("all_flights.txt");
        rename("temp.txt", "all_flights.txt");

        printf("Seat layout updated for Flight %s\n", flightID);
    }


    //
    //     DISPLAY SEATS
    //
    void showSeats(char fid[])
	{
        char row = 'A';

        printf(SKYBLUE "Flight ID : %s",fid);

        printf("\n" SKYBLUE "==================== BUSINESS CLASS ====================" RESET "\n");

        printf(AMBER "  1 2   3 4" RESET "\n");

        for (int i = 0; i < BUSINESS_ROWS; i++)
        {
            printf(PURPLE "%c " RESET, row);

            printf("%s%c%s ", 
                seats[i][0] == 'X' ? SOFTRED : GREEN, seats[i][0], RESET);
            printf("%s%c%s   ", 
                seats[i][1] == 'X' ? SOFTRED : GREEN, seats[i][1], RESET);

            printf("%s%c%s ", 
                seats[i][2] == 'X' ? SOFTRED : GREEN, seats[i][2], RESET);
            printf("%s%c%s\n", 
                seats[i][3] == 'X' ? SOFTRED : GREEN, seats[i][3], RESET);

            row++;
        }

        printf("\n" SKYBLUE "==================== ECONOMY CLASS =====================" RESET "\n");

        printf(AMBER "  1 2 3    4 5 6" RESET "\n");

        for (int i = BUSINESS_ROWS; i < TOTAL_ROWS; i++)
        {
            printf(PURPLE "%c " RESET, row);

            for (int j = 0; j < 3; j++)
                printf("%s%c%s ", seats[i][j] == 'X' ? SOFTRED : GREEN, seats[i][j], RESET);

            printf("   ");

            for (int j = 3; j < 6; j++)
                printf("%s%c%s ", seats[i][j] == 'X' ? SOFTRED : GREEN, seats[i][j], RESET);

            printf("\n");
            row++;
        }
	}
        

    //
    //  BOOK TICKET
    //
    void bookSeat()
    {
        char seat[5];

        printf(CYAN "Enter seat to book (A1, D4, E6 etc): " RESET);
        scanf("%4s", seat);

        if (!isValidSeat(seat))
        {
            printf(RED "? Invalid seat!\n" RESET);
            return;
        }

        char rowLetter = toupper(seat[0]);
        int rowIndex = rowLetter - 'A';
        int num = extractNumber(seat) - 1;

        if (seats[rowIndex][num] == 'X')
        {
            printf(SOFTRED "? Seat already booked!\n" RESET);
        }
        else
        {
            seats[rowIndex][num] = 'X';
            printf(GREEN " Seat %s booked successfully!\n" RESET, seat);
        }
    }

    //
    //  DELETE / CANCEL SEAT
    //
    void deleteSeat()
    {
        char seat[5];

        printf(CYAN "Enter seat to delete/cancel (A1, D4, E6 etc): " RESET);
        scanf("%4s", seat);

        if (!isValidSeat(seat))
        {
            printf(RED "? Invalid seat!\n" RESET);
            return;
        }

        char rowLetter = toupper(seat[0]);
        int rowIndex = rowLetter - 'A';
        int num = extractNumber(seat) - 1;

        if (seats[rowIndex][num] == '_')
        {
            printf(YELLOW " Seat %s is already available!\n" RESET, seat);
        }
        else
        {
            seats[rowIndex][num] = '_';
            printf(GREEN " Seat %s cancelled successfully!\n" RESET, seat);
        }
    }



//
//      < MAIN MENU >
//
int main()
{
    int choice;

    while (1)
    {
        printf("\n===== MAIN MENU =====\n");

        printf("1. Flight management\n");
        printf("2. Seat Booking\n");
        printf("3. Exit\n");

        printf("\n" GREEN "Enter choice: " RESET);
        scanf("%d", &choice);

        if( choice == 1 )
        {
            loadflight();

            int choice_;

            while (1)
            {
                printf("\n" SKYBLUE "==== FLIGHT MANAGEMENT SYSTEM ====\n" RESET);
                printf(PURPLE "1. Add Flight\n" RESET);
                printf(PURPLE "2. Update Flight\n" RESET);
                printf(PURPLE "3. Delete Flight\n" RESET);
                printf(PURPLE "4. Display All Flights\n" RESET);
                printf(PURPLE "5. Search by Route\n" RESET);
                printf(PURPLE "6. Search by Status\n" RESET);
                printf(PURPLE "7. Search by Airport\n" RESET);
                printf(PURPLE "8. Search by Date And Airport\n" RESET);
                printf(PURPLE "9. Exit\n" RESET);
                printf("\n" GREEN "Enter choice: " RESET);
                scanf("%d", &choice_);

                switch (choice_)
                {
                    case 1:
                        addFlight();
                        break;
                    case 2:
                        updateFlight();
                        break;
                    case 3:
                        deleteFlight();
                        break;
                    case 4:
                        displayFlights();
                        break;
                    case 5:
                        searchByRoute();
                        break;
                    case 6:
                        searchByStatus();
                        break;
                    case 7:
                        searchByAirport();
                        break;
                    case 8:
                        searchByDateandAirport();
                        break;
                    case 9:
                        saveFlights();
                        return 0;
                    default:
                        printf(RED "Invalid Choice!\n" RESET);
                }
            }
        }

        else if ( choice == 2)
        {
            loadflight();
            
            char fid[10];
            
            printf("Enter Flight ID to manage seats: ");
            scanf("%s", fid);
            
            char fid_copy[40];
            strcpy(fid_copy, fid);
            toUpper(fid_copy);
            
            int found = 0;

            for (int i = 0; i < flightcount; i++)
            {
                if (strcmp(flights[i].flightID, fid_copy) == 0)
                {
                    found = 1;
                }
            }
            
            if (!found) 
            {
                printf("Flight not found!\n");
                continue;
            }

            if( found == 1 )
            {
                char flightID[20];

                strcpy(flightID, fid_copy);

                if (!loadSeats(flightID))
                {
                    printf("No existing layout. Creating new layout...\n");
                    initSeats();
                }

                int choice;

                while (1)
                {
                    printf("\n1. Show Seats\n");
                    printf("2. Book Seat\n");
                    printf("3. Cancel Seat\n");
                    printf("4. Save & Exit\n");
                    
                    printf("Choice: ");
                    scanf("%d", &choice);

                    switch (choice)
                    {
                        case 1: 
                            showSeats(flightID); 
                            break;
                        case 2: 
                            bookSeat(); 
                            break;
                        case 3: 
                            deleteSeat(); 
                            break;
                        case 4:     
                            saveSeats(flightID); 
                            return 0;
                        default: 
                            printf("Invalid choice!\n");
                    }
                }
            }
        }

        else
        {
            break;
        }
        return 0;
    }
}