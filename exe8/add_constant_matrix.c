#include<stdio.h>
#include<stdlib.h>
#include<omp.h>


#define CONST 55.0
int main(int argc, char* argv[])
{
    if(argc < 2) {
        fprintf(stderr, "Usage: %s < thread_count;\n", argv[0]);
        return 1;
    }
    int N;
    printf("enter N: ");
    scanf("%d",&N);
    int thread_count = atoi(argv[1]);
    double *A = (double*)malloc(N * sizeof(double));
    if (!A)
    {
        fprintf(stderr, "Memory Failed\n");
        return 1;
    }
    printf("Constant : %.2f\n",CONST);

    int i;
    #pragma omp parallel for num_threads(thread_count)
    for( i = 0; i < N; i++)
    {
        A[i] = i * 1.0;
    }


    double *thread_times = (double*)calloc(thread_count, sizeof(double));
    if (!thread_times) {
        fprintf(stderr, "Memory failed\n");
        free(A);
        return 1;
    }
    FILE *fout = fopen("file3.txt", "w");
    if (!fout)
    {
        fprintf(stderr, "Failed to open\n");
        free(A); free(thread_times);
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
            A[i] = A[i] + CONST;

            fprintf(fout,"T%d computed A[%d] = %.2f\n", tid, i, A[i]);
        }

        double t_end = omp_get_wtime();
        thread_times[tid] = t_end - t_start;
    }
    double end_time = omp_get_wtime();
    printf("Results written in file2.txt !\n");
    fclose(fout);

    printf("\nVerification:\n");
    printf("A[0] = %.2f ( %.2f)\n", A[0], 0.0+CONST);
    printf("A[50] = %.2f (%.2f)\n", A[50], 50.0 + CONST);
    printf("A[%d] = %.2f (%.2f)\n", N - 1, A[N - 1],(N-1)*1.0 + CONST);

    printf("\nThreads used: %d\n", thread_count);
    printf("Total Time Elapsed for summation: %f seconds\n", end_time - start_time);


    printf("\nExecution time per thread:\n");
    for ( i = 0; i < thread_count; i++)
    {
        printf("Thread %d: %f seconds\n", i, thread_times[i]);
    }

    free(A); free(thread_times);
    return 0;
}
