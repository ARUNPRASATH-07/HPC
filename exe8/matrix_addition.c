#include<stdio.h>
#include<stdlib.h>
#include<omp.h>

#define N 1000

int main(int argc, char* argv[])
{

    if(argc < 2) {
        fprintf(stderr, "Usage: %s &lt;thread_count&gt;\n", argv[0]);
        return 1;
    }

    int thread_count = atoi(argv[1]),i;
    double *A = (double*)malloc(N * sizeof(double));
    double *B = (double*)malloc(N * sizeof(double));
    double *C = (double*)malloc(N * sizeof(double));
    if (!A || !B || !C)
    {
        fprintf(stderr, "Memory Allocation failed\n");
        return 1;
    }

    printf("Total no of Elt:%d\n",N);

    #pragma omp parallel for num_threads(thread_count)
    for( i = 0; i < N; i++)
    {
        A[i] = i * 1.0;
        B[i] = i * 2.0;
    }


    double *thread_times = (double*)calloc(thread_count, sizeof(double));
    if (!thread_times) {
        fprintf(stderr, "Memory Allocation for thread_times failed\n");
        free(A); free(B); free(C);
        return 1;
    }
    FILE *fout = fopen("file1.txt", "w");
    if (!fout)
    {
        fprintf(stderr, "Failed to open file for writing\n");
        free(A); free(B); free(C); free(thread_times);
        return 1;
    }

    double start_time = omp_get_wtime();


    #pragma omp parallel num_threads(thread_count)
    {
        int tid = omp_get_thread_num();
        double t_start = omp_get_wtime();
        #pragma omp for
        for ( i = 0; i < N; i++)
        {
            C[i] = A[i] + B[i];

            fprintf(fout,"Thread %d calculated C[%d] = %.2f\n", tid, i, C[i]);
        }

        double t_end = omp_get_wtime();
        thread_times[tid] = t_end - t_start;
    }
    double end_time = omp_get_wtime();
    printf("Results are written in mat.txt !\n");
    fclose(fout);

    printf("\nVerification:\n");
    printf("C[0] = %.2f ( %.2f)\n", C[0], A[0] + B[0]);
    printf("C[50] = %.2f ( %.2f)\n", C[50], A[50] + B[50]);
    printf("C[%d] = %.2f ( %.2f)\n", N - 1, C[N - 1], A[N - 1] + B[N - 1]);

    printf("\nThreads used: %d\n", thread_count);
    printf("Total Time Elapsed for summation: %f seconds\n", end_time - start_time);


    printf("\nExecution time per thread:\n");
    for ( i = 0; i < thread_count; i++)
    {
        printf("Thread %d: %f seconds\n", i, thread_times[i]);
    }

    free(A); free(B); free(C); free(thread_times);
    return 0;
}