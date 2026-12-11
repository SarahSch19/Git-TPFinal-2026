#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

int askString(const char *question, char *buffer, int size)
{
    printf("%s", question);
    if (fgets(buffer, size, stdin) == NULL) {
        return -1;
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';
    if (buffer[0] == '\0') {
        return -1;
    }
    return 0;
}

int saveGrid(Cell **grid, const char *name)
{
    if (grid == NULL || name == NULL || name[0] == '\0') {
        return -1;
    }

    char path[256];
    int written = snprintf(path, sizeof(path), "saves/%s.txt", name);
    if (written < 0 || (size_t)written >= sizeof(path)) {
        return -1;
    }

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            fputc(grid[i][j].status == ALIVE ? 'X' : '.', f);
        }
        fputc('\n', f);
    }

    fclose(f);
    return 0;
}

Cell **loadGrid(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        return NULL;
    }

    Cell **newGrid = createEmptyGrid();
    if (newGrid == NULL) {
        fclose(f);
        return NULL;
    }

    char line[GRID_SIZE + 8];
    for (int i = 0; i < GRID_SIZE; i++) {
        if (fgets(line, sizeof(line), f) == NULL) {
            freeGrid(newGrid);
            fclose(f);
            return NULL;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if ((int)strlen(line) != GRID_SIZE) {
            freeGrid(newGrid);
            fclose(f);
            return NULL;
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            if (line[j] == 'X') {
                newGrid[i][j].status = ALIVE;
            } else if (line[j] == '.') {
                newGrid[i][j].status = DEAD;
            } else {
                freeGrid(newGrid);
                fclose(f);
                return NULL;
            }
        }
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '\0') {
            freeGrid(newGrid);
            fclose(f);
            return NULL;
        }
    }

    fclose(f);
    return newGrid;
}
