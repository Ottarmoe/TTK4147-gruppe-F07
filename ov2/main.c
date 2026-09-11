#include <stdio.h>
#include <stdlib.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "array.h"




void allocate_big_matrix(int xdim){
    long xy_size    = 1000*1000*500;       // 4 GB (sizeof(long) = 8 bytes)
    long x_dim      = xdim;
    long y_dim      = xy_size/x_dim;   
     
    long** matrix   = malloc(y_dim*sizeof(long*));

    for(long y = 0; y < y_dim; y++){
        matrix[y] = malloc(x_dim*sizeof(long));
    }

    printf("a long is %li bytes\n", sizeof(long));
    printf("Allocation complete (press any key to continue...)\n");
    getchar();
}
void write_big_matrix(int xdim){
    long xy_size    = 1000*1000*500;       // 4 GB (sizeof(long) = 8 bytes)
    long x_dim      = xdim;
    long y_dim      = xy_size/x_dim;   
     
    long** matrix   = malloc(y_dim*sizeof(long*));

    for(long y = 0; y < y_dim; y++){
        matrix[y] = malloc(x_dim*sizeof(long));
        memset(matrix[y], 0, x_dim*sizeof(long));
    }

    printf("a long is %li bytes\n", sizeof(long));
    printf("Allocation complete (press any key to continue...)\n");
    getchar();
}

void test_insert_back(int n){
    Array A= array_new(100);
    for( int i = 0; i< n; i++)
        array_insertBack(&A, 0);
    array_destroy(A);
}
void test_expansion(int n){
    Array A= array_new(100);
    for( int i = 0; i< n; i++)
        array_insertBack(&A, i);
    for( int i = 0; i< n; i++)
        if(A.data[i] != i)
            printf("wrong data at %i, was %i\n", i, A.data[i]);
    array_destroy(A);
}

int main(int argc, char *argv[])
{
    int mode = atoi(argv[1]);

    switch(mode){
        case(0):
            allocate_big_matrix(atoi(argv[2]));
            break;
        case(1):
            write_big_matrix(atoi(argv[2]));
            break;
        case(2):
            test_insert_back(atoi(argv[2]));
            break;
        case(3):
            test_expansion(atoi(argv[2]));
        
    }

    printf("completed\n");
    return 0;
}