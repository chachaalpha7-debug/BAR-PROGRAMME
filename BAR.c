#include <stdio.h>
#include <stdlib.h>

#define ITEMS 4
#define MAX_QTY 1000

/* Reads one whole number from a line. Returns -1 if the input is invalid. */
int readNumber(void)
{
    char line[100], extra;
    int value;

    if (fgets(line, sizeof line, stdin) == NULL)
        exit(0);                      /* no more input */
    if (sscanf(line, "%d %c", &value, &extra) != 1)
        return -1;
    return value;
}

int main(void)
{
    const char *names[ITEMS] = {"Pilsner", "Tusker", "Smirnoff Ice", "Kumi kumi"};
    const char *units[ITEMS] = {"bottles", "bottles", "bottles", "glasses"};
    const int prices[ITEMS]  = {110, 100, 120, 10};
    int choice, quantity, cost, i;
    long total = 0;

    do {
        printf("\n*** Omare and Sons Bar ***\n\n");
        printf("   %-17s%5s\n", "Beer Brand", "Price");
        for (i = 0; i < ITEMS; i++)
            printf("%d. %-17s%5d\n", i + 1, names[i], prices[i]);
        printf("0. Finish and pay\n");

        printf("\nEnter your option: ");
        choice = readNumber();

        if (choice >= 1 && choice <= ITEMS) {
            i = choice - 1;
            printf("How many %s do you want? ", units[i]);
            quantity = readNumber();

            if (quantity < 1 || quantity > MAX_QTY) {
                printf("\nEnter a whole number from 1 to %d.\n", MAX_QTY);
            } else {
                cost = quantity * prices[i];
                total += cost;
#ifdef _WIN32
                system("cls");
#endif
                printf("\n%s of %s: %d, cost Kshs. %d\n",
                       units[i], names[i], quantity, cost);
                printf("Total so far: Kshs. %ld\n", total);
            }
        } else if (choice != 0) {
            printf("\nPlease enter a number from 0 to %d.\n", ITEMS);
        }
    } while (choice != 0);

    printf("\nTotal bill: Kshs. %ld\nThank you!\n", total);
    return 0;
}
