#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"

static int isValidSaveName(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return 0;
    }
    for (size_t i = 0; name[i] != '\0'; i++) {
        if (name[i] == '/' || name[i] == '\\' || name[i] == ' ') {
            return 0;
        }
    }
    if (strstr(name, "..") != NULL) {
        return 0;
    }
    return 1;
}

int saveGrid(Cell **grid, const char *name) {
    if (grid == NULL || !isValidSaveName(name)) {
        return 0;
    }

    char path[256];
    snprintf(path, sizeof(path), "saves/%s.txt", name);

    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return 0;
    }

    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            char ch = (grid[r][c].status == ALIVE) ? 'X' : '.';
            if (fputc(ch, fp) == EOF) {
                fclose(fp);
                return 0;
            }
        }
        if (fputc('\n', fp) == EOF) {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }
    return 1;
}

Cell **loadGrid(const char *path) {
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return NULL;
    }

    Cell **newGrid = createEmptyGrid();
    if (newGrid == NULL) {
        fclose(fp);
        return NULL;
    }

    char line[GRID_SIZE + 4];
    for (int r = 0; r < GRID_SIZE; r++) {
        if (fgets(line, sizeof(line), fp) == NULL) {
            freeGrid(newGrid);
            fclose(fp);
            return NULL;
        }

        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }

        if (len != (size_t)GRID_SIZE) {
            freeGrid(newGrid);
            fclose(fp);
            return NULL;
        }

        for (int c = 0; c < GRID_SIZE; c++) {
            if (line[c] == 'X') {
                newGrid[r][c].status = ALIVE;
            } else if (line[c] == '.') {
                newGrid[r][c].status = DEAD;
            } else {
                freeGrid(newGrid);
                fclose(fp);
                return NULL;
            }
        }
    }

    /* Verifie qu'il n'y a pas de lignes supplementaires non vides */
    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len > 0) {
            freeGrid(newGrid);
            fclose(fp);
            return NULL;
        }
    }

    fclose(fp);
    return newGrid;
}