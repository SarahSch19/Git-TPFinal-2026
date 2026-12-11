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
