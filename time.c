#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main() {
    int timeLimit = 5;  // seconds
    time_t start = time(NULL);
    char input;

    printf("Press any key within %d seconds!\n", timeLimit);

    // Non-blocking loop
    while (1) {
        // Check time
        if (time(NULL) - start >= timeLimit) {
            printf("\nTime's up! You failed.\n");
            return 0;
        }

        // Check if player pressed a key
        if (kbhit()) { // Windows: requires <conio.h>
            input = getch();
            printf("\nYou pressed: %c\n", input);
            printf("Success!\n");
            return 0;
        }
    }
}
