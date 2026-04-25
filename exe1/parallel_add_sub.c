#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

void perform_test(int n){
    int i,j;
    struct timeval start,end;
    double tm=0;

    int **m1=malloc(n*sizeof(int*));
    int **m2=malloc(n*sizeof(int*));
    int **res=malloc(n*sizeof(int*));

    for(i=0;i<n;i++){
        m1[i]=malloc(n*sizeof(int));
        m2[i]=malloc(n*sizeof(int));
        res[i]=malloc(n*sizeof(int));
    }

    for(i=0;i<n;i++)
        for(j=0;j<n;j++){
            m1[i][j]=rand()%100;
            m2[i][j]=rand()%100;
        }

    pid_t pid=fork();

    if(pid==0){   // child -> subtraction
        gettimeofday(&start,NULL);
        for(i=0;i<n;i++)
            for(j=0;j<n;j++)
                res[i][j]=m1[i][j]-m2[i][j];
        gettimeofday(&end,NULL);

        double delta=(end.tv_sec-start.tv_sec)*1000.0+
                     (end.tv_usec-start.tv_usec)/1000.0;
        if(tm<delta) tm=delta;
        exit(0);
    }
    else{         // parent -> addition
        gettimeofday(&start,NULL);
        for(i=0;i<n;i++)
            for(j=0;j<n;j++)
                res[i][j]=m1[i][j]+m2[i][j];
        gettimeofday(&end,NULL);

        double delta=(end.tv_sec-start.tv_sec)*1000.0+
                     (end.tv_usec-start.tv_usec)/1000.0;
        if(tm<delta) tm=delta;
    }

    printf("Parallel Matrix %dx%d Total Time: %.4f ms\n",n,n,tm);

    for(i=0;i<n;i++){ free(m1[i]); free(m2[i]); free(res[i]); }
    free(m1); free(m2); free(res);
}

int main(){
    int sizes[]={100,500,1000};
    for(int i=0;i<3;i++)
        perform_test(sizes[i]);
}