#ifndef DISPLAY_H
#define DISPLAY_H

#include <stddef.h>
#include "grid.h"

#define SYMBOL_ALIVE 'X'
#define SYMBOL_DEAD  '.'

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/*
 * Pose une question et lit une ligne au clavier dans buffer (sans le '\n').
 * Une saisie trop longue est tronquée et le reste de la ligne ignoré.
 * Retourne 0 en cas de succès, -1 en fin d'entrée (Ctrl+D).
 */
int askString(const char *question, char *buffer, size_t size);

#endif
