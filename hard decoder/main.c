#include <stdlib.h>     // 裡面放 rand 相關的東西
#include <stdio.h>
#include "encode.h"
#include "BSChannel.h"
#include "viterbi.h"





#define N 2     // rate=1/N
#define USIZE 6 // the number of inforamtion
#define M 2     // number of registers
#define P 0.1   // error probability of BSC





int main(){

    int i,j;

    // generator matrix
    int **g = malloc(N * sizeof(*g));
    int gSize = N;
    int *gColumnSize = malloc(gSize * sizeof(N));


    for(i=0;i<gSize;i++){
        g[i] = malloc((M+1) * sizeof(*(g[i])));
        gColumnSize[i] = M+1;
        for(j=0;j<(M+1);j++)
            g[i][j] = rand() & 1;   // rand()%2
    }

    printf("g(D) = \n");
    for(i=0;i<gSize;i++){
        for(j=0;j<gColumnSize[i];j++){
            printf("%d ",g[i][j]);
        }
        printf("\n");
    }
    // g[0] = malloc((M+1) * sizeof(int));
    // gColumnSize[0] = M+1;
    // g[0][0] = 1; 
    // g[0][1] = 1;
    // g[0][2] = 1;

    // g[1] = malloc((M+1) * sizeof(int));
    // gColumnSize[1] = M+1;
    // g[1][0] = 1; 
    // g[1][1] = 0;
    // g[1][2] = 1;



    // information bits
    // int u[USIZE] = {1,0,0,1,1};
    int *u = malloc(USIZE * sizeof(*u));
    int uSize = USIZE;

    for(i=0;i<uSize;i++){
        u[i] = rand() & 1;
    }



    printf("u(D) = \n");
    for(i=0;i<uSize;i++){
        printf("%d ", u[i]);
    }
    printf("\n");


    // codeword bits
    int **x;
    int xSize = N;
    int *xColumnSize = malloc(N * sizeof(int));

    x = Encode2D(u, uSize, g, gSize, gColumnSize, &xSize, &xColumnSize);

    printf("x(D) = \n");
    for(i=0;i<xSize;i++){
        for(j=0;j<xColumnSize[i];j++){
            printf("%d ",x[i][j]);
        }
        printf("\n");
    }


    // received codeword
    int **y;
    int ySize = N;
    int *yColumnSize = malloc(N * sizeof(int));

    y = BSChannel2D(x, xSize, xColumnSize, P, &ySize, &yColumnSize);

    printf("y(D) = \n");
    for(i=0;i<ySize;i++){
        for(j=0;j<yColumnSize[i];j++){
            printf("%d ",y[i][j]);
        }
        printf("\n");
    }

    int *u_hat;
    int u_hatSize;
    u_hat = Viterbi(y, ySize, yColumnSize, g, gSize, gColumnSize, uSize, M, &u_hatSize);

    printf("deoded u_hat = \n");
    for(i=0;i<u_hatSize;i++){
        printf("%d ",u_hat[i]);
    }
    printf("\n");

}