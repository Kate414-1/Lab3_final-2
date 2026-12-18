#ifndef FILEIO_H
#define FILEIO_H
#include <stdio.h>
#include "queue.h"
#define ROW_SIZE 4096
int FileWriteQueue(char *filename, struct tQueue *q, char *mode);
int FileLoadRows(char *filename, char **first, char **second);
int FileLoadNumbers(char *filename, struct tQueue *q);
int ReadRow(FILE *fp, char **row);
#endif
