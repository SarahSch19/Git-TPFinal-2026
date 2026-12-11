#ifndef FILE_H
#define FILE_H

#include "grid.h"

#define SAVE_DIR      "saves"
#define FILE_ALIVE    'X'
#define FILE_DEAD     '.'

/*
 * Sauvegarde la grille dans SAVE_DIR/<name>.txt.
 * Format : GRID_SIZE lignes de GRID_SIZE caractères ('X' vivante, '.' morte).
 * Retourne 0 en cas de succès, -1 en cas d'erreur.
 */
int saveGrid(Cell **grid, const char *name);

#endif
