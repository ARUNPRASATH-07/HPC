#include<stdio.h>
#include<mpi.h>
#include<stdlib.h>
typedef struct {
        char name[20];
        int rno;
        int mk;
        char grd;
}std;

char calgrd(int m){
        if (m>=90){return 'A';}
        else if (m>=80){return 'B';}
        else if(m>=70){return 'C';}
        else if(m>=60){return 'D';}
        else {return 'E';}
}

int main(){
        int rk,sz,n;
        int i;
        std* s1=NULL;
        std* subs1;
       double start_time,end_time;
        MPI_Init(NULL,NULL);
        MPI_Comm_size(MPI_COMM_WORLD,&sz);
        MPI_Comm_rank(MPI_COMM_WORLD,&rk);
        //start_time = MPI_Wtime();
        if(rk==0){
                FILE* fp=fopen("std.txt","r");
                if(!fp){printf("error opening file \n");
                        return 0;}
                fscanf(fp,"%d",&n);
                //printf("n= %d \n",n);

                s1=(std*)malloc(n*sizeof(std));
                for(i=0;i<n;i++){
                        fscanf(fp,"%s %d %d",s1[i].name,&s1[i].rno,&s1[i].mk);
                        //printf("%s %d %d \n",s1[i].name,s1[i].rno,s1[i].mk);

                }
                fclose(fp);
        }

        MPI_Bcast(&n,1,MPI_INT,0,MPI_COMM_WORLD);
        int chnk=n/sz;
        subs1=(std*)malloc(n*sizeof(std));
        int BL[]={20,1,1,1};//name rno mrk grd
        MPI_Aint off[]={offsetof(std,name),offsetof(std,rno),offsetof(std,mk),offsetof(std,grd)};
        MPI_Datatype typ[]={MPI_CHAR,MPI_INT,MPI_INT,MPI_CHAR};
        MPI_Datatype  MPI_std;
        MPI_Type_create_struct(4,BL,off,typ,&MPI_std);
        MPI_Type_commit(&MPI_std);

        MPI_Scatter(s1,chnk,MPI_std,subs1,chnk,MPI_std,0,MPI_COMM_WORLD);
        start_time = MPI_Wtime();
        for(i=0;i<chnk;i++){
                subs1[i].grd=calgrd(subs1[i].mk);
                printf("p%d calculated rllno %d student  grade \n",rk,subs1[i].rno);
        }
        end_time = MPI_Wtime();
        MPI_Gather(subs1,chnk,MPI_std,s1,chnk,MPI_std,0,MPI_COMM_WORLD);

        if(rk==0){
                FILE* fp=fopen("out.txt","w");
                fprintf(fp,"name\troll\tmark\tgrade\n");
                for(i=0;i<n;i++){
                        fprintf(fp,"%s \t %d \t %d \t %c\n",s1[i].name,s1[i].rno,s1[i].mk,s1[i].grd);
                }
                fclose(fp);
                printf("written\n");
                free(s1);

        }
        //end_time = MPI_Wtime();
        printf("P%d execution time: %f seconds\n", rk, end_time - start_time);


        MPI_Type_free(&MPI_std);
        MPI_Finalize();
        return 0;
}