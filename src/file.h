#ifndef FILE_H
#define FILE_H
#include "grid.h"
/* Symboles utilisés DANS LES FICHIERS (indépendants de l'affichage) */
#define FILE_ALIVE 'X'
#define FILE_DEAD '.'
/* Dossier des sauvegardes */
#define SAVES_DIR "saves"
/* Écrit la grille dans le fichier path. Retourne 0 si OK, -1 si erreur. */
int saveGrid(Cell **grid, const char *path);
#endif
