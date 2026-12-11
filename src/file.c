/*
 * Game of Life — sauvegarde et chargement de grilles
 *
 * Format : GRID_SIZE lignes de GRID_SIZE caractères,
 * 'X' pour une cellule vivante, '.' pour une cellule morte.
 */

#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *path)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? FILE_ALIVE : FILE_DEAD, file);
        }
        fputc('\n', file);
    }

    if (fclose(file) != 0) {
        return -1;
    }
    return 0;
}

Cell **loadGrid(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        return NULL;
    }

    char line[GRID_SIZE + 3]; /* GRID_SIZE caractères + \r\n + \0 */
    int valid = 1;

    for (int i = 0; i < GRID_SIZE && valid; i++) {
        if (fgets(line, sizeof(line), file) == NULL) {
            valid = 0; /* pas assez de lignes */
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) != GRID_SIZE) {
            valid = 0; /* mauvaise largeur */
            break;
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == FILE_ALIVE) {
                grid[i][j].status = ALIVE;
            } else if (line[j] == FILE_DEAD) {
                grid[i][j].status = DEAD;
            } else {
                valid = 0; /* caractère inconnu */
                break;
            }
        }
    }

    /* Rien d'autre que des lignes vides n'est accepté après la grille */
    while (valid && fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '\0') {
            valid = 0;
        }
    }

    fclose(file);
    if (!valid) {
        freeGrid(grid);
        return NULL;
    }
    return grid;
}
