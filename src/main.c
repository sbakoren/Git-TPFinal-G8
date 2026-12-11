/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 5:
                printf("Symbole vivant : ");
                scanf(" %c", &settings.symbolAlive);
                printf("Symbole mort : ");
                scanf(" %c", &settings.symbolDead);
                while (getchar() != 10 && !feof(stdin)) {}
                settings.density = askInt("Densite (0-100) : ");
                if (settings.density < 0 || settings.density > 100)
                    settings.density = 30;
                settings.toroidal = askInt("Bords toriques (0=non, 1=oui) : ") == 1;
                for (int i = 0; i < GRID_SIZE; i++)
                    for (int j = 0; j < GRID_SIZE; j++)
                        grid[i][j].status = (rand() % 100 < settings.density) ? ALIVE : DEAD;
                generation = 0;
                printGrid(grid, generation);
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
