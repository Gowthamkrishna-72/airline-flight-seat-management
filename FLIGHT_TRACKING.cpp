#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAXX 350

//
//  COLOURS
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
//   DATA STRUCTURE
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
// CLEAR SCREEN
//
void clearscreen()
{
    system("cls");
}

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
// DRAW TABLE SEPARATOR (for 7-column tables)
//
void draw_table_separator()
{
    printf(HOTPINK "+----------+------------------------------+------------------------------+--------------------+------------+----------+--------------------------------+\n" RESET);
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
                "ID", "Destination", "Date", "Time", "Gate", "Status"); // Labels preserved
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
// MAIN MENU
//
int main()
{
    loadflight();

    int choice;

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
        scanf("%d", &choice);

        switch (choice)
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

    return 0;
}