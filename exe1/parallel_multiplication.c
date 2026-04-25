#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>

typedef struct{
    int row_index;
    int data[1000];
}RowResult;

void multiply_matrices(int n){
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

    int fd[2];
    pipe(fd);
    gettimeofday(&start,NULL);

    for(i=0;i<n;i++){
        if(fork()==0){
            RowResult res;
            res.row_index=i;
            for(j=0;j<n;j++){
                res.data[j]=0;
                for(k=0;k<n;k++)
                    res.data[j]+=a[i][k]*b[k][j];
            }
            write(fd[1],&res,sizeof(res));
            exit(0);
        }
    }

    for(i=0;i<n;i++){
        RowResult temp;
        read(fd[0],&temp,sizeof(temp));
        for(j=0;j<n;j++)
            c[temp.row_index][j]=temp.data[j];
    }

    gettimeofday(&end,NULL);

    double total=(end.tv_sec-start.tv_sec)*1000.0+
                 (end.tv_usec-start.tv_usec)/1000.0;

    printf("Parallel Multiply %dx%d Time: %.4f ms\n",n,n,total);
}

int main(){
    int sizes[]={100,500,1000};
    for(int i=0;i<3;i++)
        multiply_matrices(sizes[i]);
}