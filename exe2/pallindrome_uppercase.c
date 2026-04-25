#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <mpi.h>

#define MAX 100

void toUpperCase(char str[]) {
    for(int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

int isPalindrome(char str[]) {
    int i = 0, j = strlen(str) - 1;
    while(i < j) {
        if(str[i] != str[j]) return 0;
        i++; j--;
    }
    return 1;
}

int main(int argc, char* argv[]) {
    char string[MAX];
    int comm_sz, my_rank;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    start_time = MPI_Wtime();

    MPI_Status status;

    if(my_rank != 0) {
        if(my_rank == 1) { strcpy(string, "abc"); }
        else if(my_rank == 2) { strcpy(string, "Hello"); }
        else if(my_rank == 3) { strcpy(string, "FjSFD"); }
        else if(my_rank == 4) { strcpy(string, "racecar"); }
        else if(my_rank == 5) { strcpy(string, "AbCde"); }
        else { strcpy(string, "none"); }

        int tag = (my_rank % 2 == 0) ? 2 : 1;
        MPI_Send(string, MAX, MPI_CHAR, 0, tag, MPI_COMM_WORLD);
    }
    else {
        for(int i = 1; i < comm_sz; i++) {
            MPI_Recv(string, MAX, MPI_CHAR, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
            int sender = status.MPI_SOURCE;
            int tag = status.MPI_TAG;

            if(tag == 1) {
                toUpperCase(string);
                printf(" RANk  %d TYPE  %d upper case %s\n",status.MPI_SOURCE,status.MPI_TAG,string);
            } else if(tag == 2) {
                if(isPalindrome(string))
                        printf(" RANK  %d TYPE %d %s pallindrome\n",status.MPI_SOURCE,status.MPI_TAG,string);
                else
                        printf("RANK %d TYPE %d  %s not pallindrome \n",status.MPI_SOURCE,status.MPI_TAG,string);
            }
        }
    }

    end_time = MPI_Wtime();
    printf("P%d execution time: %f seconds\n", my_rank, end_time - start_time);

    MPI_Finalize();
    return 0;
}