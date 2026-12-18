#include <stdio.h>

#define BUSINESS_ROWS 4
#define ECONOMY_ROWS 16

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
        fprintf(f, "%c1 %c2   %c3 %c4\n",
                row, row, row, row);
        row++;
    }

    fprintf(f, "\n=========== ECONOMY CLASS (3 - aisle - 3) ===========\n\n");

    // ECONOMY CLASS
    for (int r = 0; r < ECONOMY_ROWS; r++)
    {
        fprintf(f, "%c1 %c2 %c3   %c4 %c5 %c6\n",
                row, row, row, row, row, row);
        row++;
    }

    fclose(f);
    printf("Seat layout saved to seatlayout.txt\n");
}

int main()
{
    saveSeats();
    return 0;
}
