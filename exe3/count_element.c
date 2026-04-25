#include<stdio.h>
#include<mpi.h>
#include<stdlib.h>
#include<ctype.h>

int  main(){
   int rk,sz,i;
   int n=25;
   int *arr;
   int *sarr;
   int key;
   int lcnt=0,tot=0;
   double start_time,end_time;
   MPI_Init(NULL,NULL);
   MPI_Comm_size(MPI_COMM_WORLD,&sz);
   MPI_Comm_rank(MPI_COMM_WORLD,&rk);
   int lsz=n/sz;
   sarr=(int*)malloc(lsz*sizeof(int));
   start_time = MPI_Wtime();
   if(rk==0){
           arr=(int*)malloc(n*sizeof(int));
           printf("enter key:");
           fflush(stdout);
           scanf("%d",&key);
           srand(0);
           printf("ARRAY: ");
           for(i=0;i<n;i++){
                   arr[i]=rand()%10;
                   printf("%d ",arr[i]);
           }
           printf("\n KEY : %d \n ",key);
   }
   MPI_Bcast(&key,1,MPI_INT,0,MPI_COMM_WORLD);
   MPI_Scatter(arr,lsz,MPI_INT,sarr,lsz,MPI_INT,0,MPI_COMM_WORLD);
   for(i=0;i<lsz;i++){
           if(sarr[i]==key){
                   lcnt++;
           }
   }
   printf(" P%d SUB ARRAY : ",rk);
   for(i=0;i<lsz;i++){
           printf("%d ",sarr[i]);
   }
   printf("\n");

   printf(" P%d sub count =%d \n",rk,lcnt);
   MPI_Reduce(&lcnt,&tot,1,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);
   if(rk==0){
           printf("Frequency %d \n",tot);
   }
end_time = MPI_Wtime();
printf("P%d execution time: %f seconds\n", rk, end_time - start_time);
MPI_Finalize();
return 0;
}