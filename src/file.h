#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'
#define SAVES_DIR  "saves/"

#define FILE_OK          0
#define FILE_ERR_OPEN   -1
#define FILE_ERR_FORMAT -2
#define FILE_ERR_MEMORY -3

/* Sauvegarde la grille dans le fichier path. FILE_OK ou FILE_ERR_OPEN. */
int saveGrid(Cell **grid, const char *path);

/* Charge une grille depuis path dans *result. FILE_OK ou un code d'erreur. */
int loadGrid(const char *path, Cell ***result);

#endif
