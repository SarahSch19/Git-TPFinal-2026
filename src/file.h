#ifndef FILE_H
#define FILE_H

#include "grid.h"

/* Caractères utilisés dans les fichiers, indépendants des symboles d'affichage. */
#define FILE_ALIVE 'X'
#define FILE_DEAD  '.'

/* Sauvegarde la grille dans le fichier path. Retourne 0 si OK, -1 si erreur. */
int saveGrid(Cell **grid, const char *path);

/* Charge une grille depuis le fichier path. NULL si le fichier est absent ou invalide. */
Cell **loadGrid(const char *path);

#endif
