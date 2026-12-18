#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BUSINESS_ROWS 4
#define ECONOMY_ROWS 16
#define TOTAL_ROWS 20

char seats[TOTAL_ROWS][6];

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
//  CHECKING SEAT AVAILABILITY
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
//  BOOK TICKET
//
void bookSeat()
{
    char seat[5];

    printf("Enter seat to book (A1, D4, E6 etc): ");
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
//     DISPLAY SEATS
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


void saveSeats()
{
    FILE *f = fopen("seatlayout.txt", "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }

    fprintf(f, "=========== BUSINESS CLASS (2 - aisle - 2) ===========\n\n");

    char row = 'A';

    // BUSINESS CLASS
   for (int r = 0; r < BUSINESS_ROWS; r++)
    {
        fprintf(f, "%c %c %c   %c %c\n",
            'A' + r,
            seats[r][0], seats[r][1],
            seats[r][2], seats[r][3]);
        }

    fprintf(f, "\n=========== ECONOMY CLASS (3 - aisle - 3) ===========\n\n");

    // ECONOMY CLASS
    for (int r = 0; r < ECONOMY_ROWS; r++)
    {
        int rowIndex = BUSINESS_ROWS + r;
        fprintf(f, "%c %c %c %c   %c %c %c\n",
            'A' + rowIndex,
            seats[rowIndex][0], seats[rowIndex][1], seats[rowIndex][2],
            seats[rowIndex][3], seats[rowIndex][4], seats[rowIndex][5]);
    }

    fclose(f);
    printf("Seat layout saved to seatlayout.txt\n");
}

//
//  DELETE / CANCEL SEAT
//
void deleteSeat()
{
    char seat[5];

    printf("Enter seat to delete/cancel (A1, D4, E6 etc): ");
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

int main()
{
    initSeats();

    int choice;
    while (1)
    {
        printf("\n========= MENU =========\n");
        printf("1. Show Seats\n");
        printf("2. Book Seat\n");
        printf("3. Delete/Cancel Seat\n"); 
        printf("4. Exit\n");

        printf("Choose: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: 
                showSeats(); 
                break;
            case 2: 
                bookSeat(); 
                break;
            case 3:
                deleteSeat();
                break;
            case 4:
                saveSeats();
                return 0;
            default: 
                printf("Invalid choice!\n");
        }
    }
}
