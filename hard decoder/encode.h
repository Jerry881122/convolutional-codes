#ifndef ENCODE_H
#define ENCODE_H

int *Encode(int *u, int uSize, int *g, int gSize, int *returnSize);

int **Encode2D(int *u, int uSize, int **g, int gSize, int *gColumnSize, int *returnSize, int **returnColumnSize);

#endif