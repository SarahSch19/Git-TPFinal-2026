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
    (void)grid;
    (void)name;
    return -1;
}

Cell **loadGrid(const char *path)
{
    (void)path;
    return NULL;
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

