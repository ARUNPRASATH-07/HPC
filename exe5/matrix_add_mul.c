#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define BILLION 1000000000.0

void* add(void* arg) {
    void** args = (void**)arg;
    int** A = (int**)args[0];
    int** B = (int**)args[1];
    int** Res = (int**)args[2];
    int* dims = (int*)args[3];
    int r1 = dims[0];
    int c1 = dims[1];
    int i, j;

    for(i = 0; i < r1; i++) {
        for(j = 0; j < c1; j++) {
            Res[i][j] = A[i][j] + B[i][j];
        }
    }
    pthread_exit(NULL);
}

void* mul(void* arg) {
    void** args = (void**)arg;
    int** A = (int**)args[0];
    int** B = (int**)args[1];
    int** Res = (int**)args[2];
    int* dims = (int*)args[3];
    int r1 = dims[0];
    int c1 = dims[1];
    int c2 = dims[2];
    int i, j, k;

    for(i = 0; i < r1; i++) {
        for(j = 0; j < c2; j++) {
            Res[i][j] = 0;
            for(k = 0; k < c1; k++) {
                Res[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

int** allocateMatrix(int r, int c) {
    int** mat = (int**)malloc(r * sizeof(int*));
    int i;
    for (i = 0; i < r; i++) {
        mat[i] = (int*)malloc(c * sizeof(int));
    }
    return mat;
}

void freeMatrix(int** mat, int r) {
    int i;
    for (i = 0; i < r; i++) {
        free(mat[i]);
    }
    free(mat);
}

int main() {
    pthread_t t1, t2;
    int r1, c1, r2, c2, i, j;
    struct timespec start_add, end_add, start_mul, end_mul;
    double time_add, time_mul;

    printf("Enter r c for A: ");
    scanf("%d %d", &r1, &c1);
    printf("Enter r c for B: ");
    scanf("%d %d", &r2, &c2);

    if(c1 != r2) {
        printf("Matrix multiplication not possible!\n");
        return 0;
    }

    int** A = allocateMatrix(r1, c1);
    int** B = allocateMatrix(r2, c2);
    int** Add = allocateMatrix(r1, c1);
    int** Mul = allocateMatrix(r1, c2);

    printf("Enter elements of Matrix A:\n");
    for(i = 0; i < r1; i++)
        for(j = 0; j < c1; j++)
            scanf("%d", &A[i][j]);

    printf("Enter elements of Matrix B:\n");
    for(i = 0; i < r2; i++)
        for(j = 0; j < c2; j++)
            scanf("%d", &B[i][j]);

    int arg1[2] = {r1, c1};
    int arg2[3] = {r1, c1, c2};

    void* addargs[4] = {A, B, Add, arg1};
    void* mulargs[4] = {A, B, Mul, arg2};

    clock_gettime(CLOCK_MONOTONIC, &start_add);
    pthread_create(&t1, NULL, add, addargs);
    pthread_join(t1, NULL);
    clock_gettime(CLOCK_MONOTONIC, &end_add);

    clock_gettime(CLOCK_MONOTONIC, &start_mul);
    pthread_create(&t2, NULL, mul, mulargs);
    pthread_join(t2, NULL);
    clock_gettime(CLOCK_MONOTONIC, &end_mul);

    time_add = (end_add.tv_sec - start_add.tv_sec) + (end_add.tv_nsec - start_add.tv_nsec) / BILLION;
    time_mul = (end_mul.tv_sec - start_mul.tv_sec) + (end_mul.tv_nsec - start_mul.tv_nsec) / BILLION;

    if(r1 == r2 && c1 == c2) {
        printf("\nAdd Res:\n");
        for(i = 0; i < r1; i++) {
            for(j = 0; j < c1; j++) printf("%d ", Add[i][j]);
            printf("\n");
        }
    }

    printf("\nMul Res:\n");
    for(i = 0; i < r1; i++) {
        for(j = 0; j < c2; j++) printf("%d ", Mul[i][j]);
        printf("\n");
    }

    printf("\naddition: %lf seconds\n", time_add);
    printf("multiplication: %lf seconds\n", time_mul);

    freeMatrix(A, r1);
    freeMatrix(B, r2);
    freeMatrix(Add, r1);
    freeMatrix(Mul, r1);

    return 0;
}