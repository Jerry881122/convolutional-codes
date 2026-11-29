#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "encode.h"


int *Encode(int *u, int uSize, int *g, int gSize, int *returnSize){
    
    int *ans = malloc((uSize + gSize - 1) * sizeof(*ans));
    if(ans==NULL) return NULL;
    
    int i,j;
    for(i=0;i<uSize+gSize-1;i++){
        int tmp=0;
        for(j=0;j<gSize;j++){
            if(i-j>=0 && i-j<uSize)  // u[k]=0, if k<0 || k>=uSize
                tmp ^= u[i-j]&g[j];
        }
        ans[i] = tmp;
    }

    *returnSize = uSize + gSize -1;
    return ans;
}



int **Encode2D(int *u, int uSize, int **g, int gSize, int *gColumnSize, int *returnSize, int **returnColumnSize){
    int **ans = malloc(gSize * sizeof(*ans));
    if(ans==NULL) return NULL;

    int i=0,j=0;
    for(i=0;i<gSize;i++){
        int outlen = 0;
        ans[i] = Encode(u,uSize,g[i],gColumnSize[i],&outlen);
        if(ans[i]==NULL){   // memory allocation failure
            for(j=0;j<i;j++)
                free(ans[j]);
            free(ans);
            return NULL;
        }

        (*returnColumnSize)[i] = outlen;
    }

    *returnSize = gSize;
    return ans;
}