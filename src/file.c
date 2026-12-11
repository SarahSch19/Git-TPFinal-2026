/*
 * Game of Life — sauvegarde et chargement de grilles
 */

#include <stdio.h>
#include <string.h>
#include "file.h"

int saveGrid(Cell **grid, const char *name)
{
    char path[256];

    /* Nom vide ou contenant un '/' : refusé (on reste dans SAVE_DIR) */
    if (name == NULL || name[0] == '\0' || strchr(name, '/') != NULL) {
        return -1;
    }

    int written = snprintf(path, sizeof(path), "%s/%s.txt", SAVE_DIR, name);
    if (written < 0 || (size_t) written >= sizeof(path)) {
        return -1;
    }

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
