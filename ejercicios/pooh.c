#include <stdio.h>
#include <omp.h>

int pooh(int ID, double[]){
    //
}

int main(){

    double A[1000];
    omp_set_num_threads(4);
    #pragma omp parallel
    {
        int ID = omp_get_thread_num(); // como el rank en MPI
        int nthrds = omp_get_num_threads(); // Número total de hilos
        pooh(ID, A);
    }
    printf("all done\n");
}
