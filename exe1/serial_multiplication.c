#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

void multiply_matrices_serial(int n){
    int i,j,k;
    struct timeval start,end;

    int **a=malloc(n*sizeof(int*));
    int **b=malloc(n*sizeof(int*));
    int **c=malloc(n*sizeof(int*));

    for(i=0;i<n;i++){
        a[i]=malloc(n*sizeof(int));
        b[i]=malloc(n*sizeof(int));
        c[i]=malloc(n*sizeof(int));
    }

    for(i=0;i<n;i++)
        for(j=0;j<n;j++){
            a[i][j]=rand()%10;
            b[i][j]=rand()%10;
        }

    gettimeofday(&start,NULL);
    for(i=0;i<n;i++)
        for(j=0;j<n;j++){
            c[i][j]=0;
            for(k=0;k<n;k++)
                c[i][j]+=a[i][k]*b[k][j];
        }
    gettimeofday(&end,NULL);

    double total=(end.tv_sec-start.tv_sec)*1000.0+
                 (end.tv_usec-start.tv_usec)/1000.0;

    printf("\nSerial Multiply %dx%d Time: %.4f ms\n",n,n,total);

    for(i=0;i<n;i++){ free(a[i]); free(b[i]); free(c[i]); }
    free(a); free(b); free(c);
}

int main(){
    int sizes[]={100,500,1000};
    for(int i=0;i<3;i++)
        multiply_matrices_serial(sizes[i]);
}