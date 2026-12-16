/*Description: <Describe what this program does briefly>
Programmed by: James Ron G. Bobadilla S18B
Last modified: <date when last revision was made>
Version: <version number>
[Acknowledgements: <list of sites or borrowed libraries and sources>]
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* This function computes for the area of a triangle
Precondition: base and height are non-negative values
@param base is the base measurement of the triangle in cm
@param height is the height measurement of the triangle in cm
@return the resulting area of the triangle

float
getAreaTri (float base, float height)
{
	return
}
*/

void showMenu() {
    system("cls"); // use "clear" if on Linux/Mac
    printf("===============================================================================================================================================\n");
    printf("==                                _/          _/  _/_/_/_/  _/          _/_/_/    _/_/    _/      _/  _/_/_/_/                               ==\n");
    printf("==                                _/          _/  _/        _/        _/        _/    _/  _/_/  _/_/  _/                                     ==\n");
    printf("==                               _/    _/    _/  _/_/_/    _/        _/        _/    _/  _/  _/  _/  _/_/_/                                  ==\n");
    printf("==                                 _/  _/  _/    _/        _/        _/        _/    _/  _/      _/  _/                                      ==\n");
    printf("==                                  _/  _/      _/_/_/_/  _/_/_/_/    _/_/_/    _/_/    _/      _/  _/_/_/_/                                 ==\n");
    printf("===============================================================================================================================================\n");
    printf("   _/          _/_/_/                                                  _/                      _/_/_/    _/                            _/    ==\n");
    printf(" _/_/          _/    _/  _/  _/_/    _/_/      _/_/_/    _/_/_/      _/_/_/_/    _/_/        _/        _/_/_/_/    _/_/_/  _/  _/_/  _/_/_/_/==\n");
    printf("  _/          _/_/_/    _/_/      _/_/_/_/  _/_/      _/_/            _/      _/    _/        _/_/      _/      _/    _/  _/_/        _/     ==\n");
    printf(" _/          _/        _/        _/            _/_/      _/_/        _/      _/    _/            _/    _/      _/    _/  _/          _/      ==\n");
    printf("_/  _/      _/        _/          _/_/_/  _/_/_/    _/_/_/            _/_/    _/_/        _/_/_/        _/_/    _/_/_/  _/            _/_/   ==\n");
    printf("===============================================================================================================================================\n");
    printf("      _/_/            _/_/_/                                                  _/                    _/_/_/_/            _/    _/             ==\n");
    printf("   _/    _/          _/    _/  _/  _/_/    _/_/      _/_/_/    _/_/_/      _/_/_/_/    _/_/        _/        _/    _/      _/_/_/_/          ==\n");
    printf("      _/            _/_/_/    _/_/      _/_/_/_/  _/_/      _/_/            _/      _/    _/      _/_/_/      _/_/    _/    _/               ==\n");
    printf("   _/              _/        _/        _/            _/_/      _/_/        _/      _/    _/      _/        _/    _/  _/    _/                ==\n");
    printf("_/_/_/_/  _/      _/        _/          _/_/_/  _/_/_/    _/_/_/            _/_/    _/_/        _/_/_/_/  _/    _/  _/      _/_/             ==\n");
    printf("===============================================================================================================================================\n");
}

void startGame() {
    system("cls");
    printf("Game is starting...\n");
    printf("Press Enter to return to menu.\n");
    getchar(); // consume newline
    getchar(); // wait for user input
}

void exitGame() {
    system("cls");
    printf("Exiting game... Goodbye!\n");
}

int main() {
    int choice;
    
    do {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                startGame();
                break;
            case 2:
                exitGame();
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 2);

    return 0;
}

