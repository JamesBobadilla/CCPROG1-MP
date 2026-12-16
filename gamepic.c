#include <stdio.h>
#include <stdlib.h>

// Clear screen function (Windows)
void clearScreen() {
    system("cls"); // use "clear" if on Linux/Mac
}

void gameEnding(int perfectPhotos, int totalPhotos) {
    int perfectScoreThreshold = totalPhotos;       // Perfect Ending if all photos are perfect
    int neutralScoreThreshold = totalPhotos / 2;   // Neutral Ending if at least half are perfect

    clearScreen();
    printf("=== GAME ENDING ===\n\n");

    if (perfectPhotos >= perfectScoreThreshold) {
        printf("PERFECT ENDING:\n");
        printf("Anya captured every moment perfectly in all her outings!\n");
        printf("Her photos impressed everyone and her efforts were flawless!\n");
        printf("Congratulations! You achieved the Perfect Ending!\n");
    } else if (perfectPhotos >= neutralScoreThreshold) {
        printf("NEUTRAL ENDING:\n");
        printf("Anya got some great shots, but not all were perfect.\n");
        printf("She learned from her experiences and there is room for improvement.\n");
    } else {
        printf("BAD ENDING:\n");
        printf("Anya struggled to capture memorable moments.\n");
        printf("Most of her photos were not good, and she faces some disappointment.\n");
    }

    printf("\nPress Enter to exit...\n");
    getchar(); // pause before exiting
}

int main() {
    int perfectPhotos, totalPhotos;

    printf("Enter number of perfect photos: ");
    scanf("%d", &perfectPhotos);

    printf("Enter total number of photo opportunities: ");
    scanf("%d", &totalPhotos);

    gameEnding(perfectPhotos, totalPhotos);

    return 0;
}
