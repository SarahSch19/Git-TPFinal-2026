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

/*
 * Lit la fin d'une ligne : accepte "\n", "\r\n", ou la fin du fichier si
 * c'est la dernière ligne. Retourne 0 si la fin de ligne est valide, -1 sinon.
 */
static int readEndOfLine(FILE *file, int isLastLine)
{
    int c = fgetc(file);

    if (c == '\r') {
        c = fgetc(file);
    }
    if (c == '\n') {
        return 0;
    }
    if (c == EOF && isLastLine) {
        return 0;
    }
    return -1;
}

Cell **loadGrid(const char *path, const char **error)
{
    const char *dummy;
    if (error == NULL) {
        error = &dummy;
    }

    if (path == NULL || path[0] == '\0') {
        *error = "chemin vide";
        return NULL;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        *error = "fichier introuvable ou illisible";
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fclose(file);
        *error = "mémoire insuffisante";
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int c = fgetc(file);
            if (c == FILE_ALIVE) {
                grid[i][j].status = ALIVE;
            } else if (c == FILE_DEAD) {
                grid[i][j].status = DEAD;
            } else {
                *error = (c == EOF || c == '\n' || c == '\r')
                         ? "taille de grille invalide"
                         : "caractère inconnu dans le fichier";
                fclose(file);
                freeGrid(grid);
                return NULL;
            }
        }
        if (readEndOfLine(file, i == GRID_SIZE - 1) != 0) {
            *error = "taille de grille invalide";
            fclose(file);
            freeGrid(grid);
            return NULL;
        }
    }

    /* Rien ne doit suivre la dernière ligne */
    if (fgetc(file) != EOF) {
        *error = "taille de grille invalide";
        fclose(file);
        freeGrid(grid);
        return NULL;
    }

    fclose(file);
    return grid;
}
