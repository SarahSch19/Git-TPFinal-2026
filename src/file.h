#ifndef FILE_H
#define FILE_H

#include "grid.h"

int saveGrid(Cell **grid, const char *name);

Cell **loadGrid(const char *path);

#endif