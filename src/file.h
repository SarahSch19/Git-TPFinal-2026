#ifndef FILE_H
#define FILE_H

#include "grid.h"

/* Sauvegarde la grille dans saves/<name>.txt. Retourne 0 si succès, -1 sinon. */
int saveGrid(Cell **grid, const char *name);

/* Charge une grille depuis le chemin path. Retourne la nouvelle grille ou NULL si erreur. */
Cell **loadGrid(const char *path);

/* Demande une chaîne de caractères à l'utilisateur (sans le \n final). */
int askString(const char *question, char *buffer, int size);

#endif
