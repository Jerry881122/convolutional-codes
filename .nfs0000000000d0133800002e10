#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "viterbi.h"

typedef struct Node{
    int *data;      // store the decoded information bits
    int capacity;   // the capacity of data array;
    int top;        // top index (needing ?)
    int state;
    int BM;
    int PM;
    int used;       // use to determine whether Node is used or not
} Node;

Node *CreatNode(int num){
    Node *newNode = malloc(sizeof(*newNode));
    newNode->data = malloc(num * sizeof(int));
    newNode->capacity = num;
    newNode->top = 0;
    newNode->state = 0;
    newNode->BM = 0;
    newNode->PM = 0;
    newNode->used = false;

    return newNode;
}

void NodeCopy(Node *des, const Node *source){
    memcpy(des->data, source->data, source->capacity * sizeof(int));
    des->capacity = source->capacity;
    des->top = source->top;
    des->state = source->state;
    des->BM = source->BM;
    des->PM = source->PM;
    des->used = source->used;
}

void showNode(Node *node){
    if(node==NULL || node->used==false){
        printf("node is EMPTY !!\n");
        return;
    }
    int i;

    printf("data =   ");
    for(i=0;i<node->top;i++)
        printf("%d  ",node->data[i]);
    printf("\n");

    printf("top = %d\n",node->top);
    printf("state = %d\n",node->state);
    printf("BM = %d\n",node->BM);
    printf("PM = %d\n",node->PM);

}

int *Viterbi(int **rx, int rxSize, int *rxColumnSize, int **g, int gSize, int *gColumnSize, int uSize, int m, int *returnSize){   // m: memory size
    int i,j,k,h;

    int *ans = malloc(uSize * sizeof(*ans));
    if(ans==NULL)   return NULL;

    int MAX_SURVIVE = (int)(1<<m);
    Node **survive = malloc(MAX_SURVIVE * sizeof(*survive));      // 每個 state 有一個 survivor (2^m)
    for(i=0;i<MAX_SURVIVE;i++) survive[i] = CreatNode(uSize+m);   // initialize all survive
    survive[0]->used = true;  // start point


    int MAX_BRANCH = (int)(1<<(m+1));
    Node **branch = malloc(MAX_BRANCH * sizeof(*branch));  // 共會 branch 成兩倍 survivors (2 * 2^m),  index{0,1} 放走到 state0 的 branch (0 放上, 1放下), index{2,3} 放走到 state1 的 branch (0 放上, 1放下)
    for(i=0;i<MAX_BRANCH;i++) branch[i] = CreatNode(uSize+m);

    
    for(i=0;i<uSize;i++){

        // splitting
        for(h=0;h<MAX_SURVIVE;h++){

            // printf("h = %d   ",h);
        
            if(survive[h]->used == true){
                
                // printf("Doing split\n");

                // survivor 走 branch 0
                int trans0 = survive[h]->state >> 1;    // next state
                int index0;                             // next index

                if(branch[trans0*2]->used == false) index0 = trans0 * 2;
                else index0 = (trans0 * 2) + 1;

                NodeCopy(branch[index0], survive[h]);
                branch[index0]->used = true;
                branch[index0]->state = trans0;
                branch[index0]->data[branch[index0]->top] = 0;
                branch[index0]->top++;
                
                // 計算 BM (branch metric)
                int *y_hat = malloc(gSize * sizeof(*y_hat));    // 有 gSize 個解碼輸出
                int BM = 0; // branch metric
                for(j=0;j<gSize;j++){   
                    y_hat[j] = 0;
                    for(k=0;k<gColumnSize[0];k++){
                        if(i-k>=0)  // u[i-k]=0, if i-k < 0
                            y_hat[j] ^= branch[index0]->data[i-k] & g[j][k];
                    }
                    // printf("\nrx = %d\n", rx[j][i]);
                    // printf("y_hat = %d\n", y_hat[j]);
                    BM += y_hat[j] ^ rx[j][i];  // y XOR y_hat
                }
                branch[index0]->BM = BM;
                branch[index0]->PM += BM;



                // survivor 走 branch 1
                int trans1 = survive[h]->state >> 1 | (1 << (m-1));
                int index1;

                if(branch[trans1*2]->used == false) index1 = trans1 * 2;
                else index1 = (trans1 * 2) + 1;

                NodeCopy(branch[index1], survive[h]);
                branch[index1]->used = true;
                branch[index1]->state = trans1;
                branch[index1]->data[branch[index1]->top] = 1;
                branch[index1]->top++;

                // 計算 BM (branch metric)
                BM = 0;
                for(j=0;j<gSize;j++){   
                    y_hat[j] = 0;
                    for(k=0;k<gColumnSize[0];k++){
                        if(i-k>=0)  // u[i-k]=0, if i-k < 0
                            y_hat[j] ^= branch[index1]->data[i-k] & g[j][k];
                    }
                    BM += y_hat[j] ^ rx[j][i];  // y XOR y_hat
                    // printf("\nrx = %d\n", rx[j][i]);
                    // printf("y_hat = %d\n", y_hat[j]);
                }
                branch[index1]->BM = BM;
                branch[index1]->PM += BM;



            }
            // else{
            //     printf("NO split\n");
            // }
        }

        // printf("\n\nResults of branch\n");
        // for(j=0;j<MAX_BRANCH;j++){
        //     printf("j = %d  (state %d)\n",j,j/2);
        //     showNode(branch[j]);
        //     printf("\n");
        // }
        // fflush(stdout); // 確保訊息先顯示在終端機上
        // getchar();
        // printf("\n\n//////////////////////////////\n\n");

        // compare
        for(h=0;h<MAX_SURVIVE;h++){
            int index0 = h*2;
            int index1 = (h*2) + 1;
            if(branch[index0]->used==false && branch[index1]->used==false)
                continue;
            else if(branch[index0]->used==true && branch[index1]->used==true){   // compare PM value
                if(branch[index0]->PM <= branch[index1]->PM){
                    NodeCopy(survive[h],branch[index0]);
                }
                else{
                    NodeCopy(survive[h],branch[index1]);
                }
            }
            else if(branch[index0]->used){   // index0: true, index1: false
                NodeCopy(survive[h],branch[index0]);
            }
            else{   // index0: false, index1: true
                NodeCopy(survive[h],branch[index1]);
            }
        }

        // printf("\n\n RESULTS of survivor\n");
        // for(j=0;j<MAX_SURVIVE;j++){
        //     printf("j = %d  (state %d)\n",j,j/2);
        //     showNode(survive[j]);
        //     printf("\n");
        // }
        // fflush(stdout); // 確保訊息先顯示在終端機上
        // getchar();
        // printf("\n\n//////////////////////////////\n\n");

        for(h=0;h<MAX_BRANCH;h++)   // reset all branch
            branch[h]->used = false;


    }
    
    for(i=uSize;i<uSize+m;i++){   // decode tail bits
        // splitting
        for(h=0;h<MAX_SURVIVE;h++){

            if(survive[h]->used == true){
                
                // survivor 走 branch 0
                int trans0 = survive[h]->state >> 1;    // next state
                int index0;                             // next index

                if(branch[trans0*2]->used == false) index0 = trans0 * 2;
                else index0 = (trans0 * 2) + 1;

                NodeCopy(branch[index0], survive[h]);
                branch[index0]->used = true;
                branch[index0]->state = trans0;
                branch[index0]->data[branch[index0]->top] = 0;
                branch[index0]->top++;
                
                // 計算 BM (branch metric)
                int *y_hat = malloc(gSize * sizeof(*y_hat));    // 有 gSize 個解碼輸出
                int BM = 0; // branch metric
                for(j=0;j<gSize;j++){   
                    y_hat[j] = 0;
                    for(k=0;k<gColumnSize[0];k++){
                        if(i-k>=0)  // u[i-k]=0, if i-k < 0
                            y_hat[j] ^= branch[index0]->data[i-k] & g[j][k];
                    }
                    // printf("\nrx = %d\n", rx[j][i]);
                    // printf("y_hat = %d\n", y_hat[j]);
                    BM += y_hat[j] ^ rx[j][i];  // y XOR y_hat
                }
                branch[index0]->BM = BM;
                branch[index0]->PM += BM;
            }
        }

        // compare
        for(h=0;h<MAX_SURVIVE;h++){
            int index0 = h*2;
            int index1 = (h*2) + 1;
            if(branch[index0]->used==false && branch[index1]->used==false)
                continue;
            else if(branch[index0]->used==true && branch[index1]->used==true){   // compare PM value
                if(branch[index0]->PM <= branch[index1]->PM){
                    NodeCopy(survive[h],branch[index0]);
                }
                else{
                    NodeCopy(survive[h],branch[index1]);
                }
            }
            else if(branch[index0]->used){   // index0: true, index1: false
                NodeCopy(survive[h],branch[index0]);
            }
            else{   // index0: false, index1: true
                NodeCopy(survive[h],branch[index1]);
            }
        }

        for(h=0;h<MAX_BRANCH;h++)   // reset all branch
            branch[h]->used = false;
    }

    // return ans;
    *returnSize = uSize;
    memcpy(ans, survive[0]->data, uSize*sizeof(int));
    return ans;
}