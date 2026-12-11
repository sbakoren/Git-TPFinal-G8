/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "file.h"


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
            case 3: {
                char name[64];
                char path[128];
                if (askString("Nom de la sauvegarde : ", name, sizeof(name)) != 0) {
                    break;
                }
                snprintf(path, sizeof(path), "%s%s.txt", SAVES_DIR, name);
                if (saveGrid(grid, path) == FILE_OK) {
                    printf("Grille sauvegardée dans %s\n", path);
                } else {
                    printf("Erreur : impossible de sauvegarder dans %s\n", path);
                }
                break;
            }
    
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
