#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BUSINESS_ROWS 4
#define ECONOMY_ROWS 16
#define TOTAL_ROWS 20

char seats[TOTAL_ROWS][6];

//
// INITIALIZE SEATS
//
void initSeats()
{
    for (int i = 0; i < TOTAL_ROWS; i++)
        for (int j = 0; j < 6; j++)
            seats[i][j] = '_';
}

//
// CONVERT SEAT NUMBER
//
int extractNumber(char seat[])
{
    int num = 0;

    for (int i = 1; seat[i] != '\0'; i++)
    {
        if (!isdigit(seat[i]))
            return -1;

        num = num * 10 + (seat[i] - '0');
    }
    return num;
}

//
// CHECK SEAT VALIDITY
//
int isValidSeat(char seat[])
{
    if (strlen(seat) < 2 || strlen(seat) > 3)
        return 0;

    char row = toupper(seat[0]);
    if (row < 'A' || row > 'T')
        return 0;

    int num = extractNumber(seat);
    if (num < 1)
        return 0;

    int rowIndex = row - 'A';

    if (rowIndex < BUSINESS_ROWS)
        return num <= 4;
    else
        return num <= 6;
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
// BOOK SEAT
//
void bookSeat()
{
    char seat[5];
    printf("Enter seat to book: ");
    scanf("%4s", seat);

    if (!isValidSeat(seat))
    {
        printf("Invalid seat!\n");
        return;
    }

    char rowLetter = toupper(seat[0]);
    int rowIndex = rowLetter - 'A';
    int num = extractNumber(seat) - 1; // make it 0-indexed

    if (seats[rowIndex][num] == 'X')
        printf("Seat already booked!\n");
    else
    {
        seats[rowIndex][num] = 'X';
        printf("Seat %s booked successfully!\n", seat);
    }
}

//
// DELETE / CANCEL SEAT
//
void deleteSeat()
{
    char seat[5];
    printf("Enter seat to cancel: ");
    scanf("%4s", seat);

    if (!isValidSeat(seat))
    {
        printf("Invalid seat!\n");
        return;
    }

    char rowLetter = toupper(seat[0]);
    int rowIndex = rowLetter - 'A';
    int num = extractNumber(seat) - 1; // 0-indexed

    if (seats[rowIndex][num] == '_')
        printf("Seat %s is already available!\n", seat);
    else
    {
        seats[rowIndex][num] = '_';
        printf("Seat %s has been deleted/cancelled successfully!\n", seat);
    }
}

//
// SHOW SEATS
//
void showSeats()
{
    char row = 'A';

    printf("\n===== BUSINESS CLASS =====\n");
    printf("   1 2   3 4\n"); 

    for (int i = 0; i < BUSINESS_ROWS; i++)
    {
        printf("%c ", row);
        printf("%c %c   %c %c\n",
               seats[i][0], seats[i][1],
               seats[i][2], seats[i][3]);
        row++;
    }

    printf("\n===== ECONOMY CLASS =====\n");
    printf("   1 2 3   4 5 6\n"); 

    for (int i = BUSINESS_ROWS; i < TOTAL_ROWS; i++)
    {
        printf("%c ", row);
        printf("%c %c %c   %c %c %c\n",
               seats[i][0], seats[i][1], seats[i][2],
               seats[i][3], seats[i][4], seats[i][5]);
        row++;
    }
}

//
// MAIN PROGRAM
//
int main()
{
    char flightID[20];

    printf("Enter Flight ID: ");
    scanf("%s", flightID);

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
            case 1: showSeats(); break;
            case 2: bookSeat(); break;
            case 3: deleteSeat(); break;
            case 4: saveSeats(flightID); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}