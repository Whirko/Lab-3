#ifndef FILEIO_H
#define FILEIO_H

#include "stack.h"

int file_read(char *filename);

int file_write(char *filename, Node *stack_top,
               char *mode);

#endif