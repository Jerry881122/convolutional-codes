#include <stdlib.h>
#include <stdio.h>
#include "BSChannel.h"

int *BSChannel(int *x, int xSize, double p){
    int *out = malloc(xSize * sizeof(*out));
    if(out==NULL) return NULL;

    int i;
    for(i=0;i<xSize;i++){
        if((double)rand()/((double)RAND_MAX+1.0) < p) // limit the output the rand() between [0,1)
            out[i] = x[i]^1;     // invert;
        else
            out[i] = x[i];
    }
    return out;
}

int **BSChannel2D(int **x, int xSize, int *xColumnSize, double p, int *returnSize, int **returnColumnSize){
    int **ans = malloc(xSize * sizeof(*ans));
    if(ans==NULL) return NULL;

    int i,j,k;

    for(i=0;i<xSize;i++){
        (*returnColumnSize)[i] = xColumnSize[0];
        ans[i] = malloc(xColumnSize[0] * sizeof(int));
        if(ans[i]==NULL){
            for(k=0;k<i;k++)
                free(ans[k]);
            free(ans);
            return NULL;
        }
        for(j=0;j<xColumnSize[0];j++){
            if((double)rand()/((double)RAND_MAX+1.0) < p)
                ans[i][j] = x[i][j] ^ 1;
            else   
                ans[i][j] = x[i][j];
        }
    }
    *returnSize = xSize;
    return ans;
}