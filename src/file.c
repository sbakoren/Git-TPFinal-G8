/*
 * Game of Life — sauvegarde et chargement d'une grille
 */

#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *path)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return FILE_ERR_OPEN;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? FILE_ALIVE : FILE_DEAD, file);
        }
        fputc('\n', file);
    }

    if (fclose(file) != 0) {
        return FILE_ERR_OPEN;
    }
    return FILE_OK;
}

int loadGrid(const char *path, Cell ***result)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return FILE_ERR_OPEN;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        return FILE_ERR_MEMORY;
    }

    /* GRID_SIZE caractères + \r\n + \0 */
    char line[GRID_SIZE + 3];
    int status = FILE_OK;
    int row = 0;

    while (status == FILE_OK && fgets(line, sizeof(line), file) != NULL) {
        size_t len = strcspn(line, "\r\n");

        /* Les lignes vides ne sont tolérées qu'à la fin du fichier */
        if (len == 0) {
            if (row < GRID_SIZE) {
                status = FILE_ERR_FORMAT;
            }
            continue;
        }
        if (row >= GRID_SIZE || len != GRID_SIZE) {
            status = FILE_ERR_FORMAT;
            break;
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == FILE_ALIVE) {
                grid[row][j].status = ALIVE;
            } else if (line[j] == FILE_DEAD) {
                grid[row][j].status = DEAD;
            } else {
                status = FILE_ERR_FORMAT;
                break;
            }
        }
        row++;
    }
    fclose(file);

    if (status == FILE_OK && row != GRID_SIZE) {
        status = FILE_ERR_FORMAT;
    }
    if (status != FILE_OK) {
        freeGrid(grid);
        return status;
    }

    *result = grid;
    return FILE_OK;
}
