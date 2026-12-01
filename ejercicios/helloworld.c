#include <stdio.h>
#include <omp.h>

int main(){
    // Región paralela con número de hilos por defecto
    #pragma omp parallel
    {
        
        printf("hello ");
        printf("world \n");
    }
}