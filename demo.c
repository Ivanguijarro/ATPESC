/*
    Rellena un array con los números del 1 al 1000.
    Calcula en paralelo su suma y su máximo.
*/
#include <stdio.h>
#include <omp.h>
#define N 1000

int main(void)
{
    int a[N];
    long sum = 0, max_local = 0;
    double t0 = omp_get_wtime();

    /* parallel for: reparte las iteraciones; cada a[i] es independiente */
    #pragma omp parallel for
    for (int i = 0; i < N; i++)
        a[i] = i + 1;

    /* reduction: cada hilo suma en su copia y al final se combinan */
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < N; i++)
        sum += a[i];

    /* parallel: todos los hilos ejecutan el bloque */
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int nth = omp_get_num_threads();
        int mine = 0;

        /* single: un solo hilo; barrera implicita al final */
        #pragma omp single
        printf("Equipo de %d hilos\n", nth);

        /* reparto SPMD a mano */
        for (int i = id; i < N; i += nth)
            if (a[i] > mine) mine = a[i];

        /* critical: de uno en uno sobre la variable compartida */
        #pragma omp critical
        if (mine > max_local) max_local = mine;

        /* barrier: nadie sigue hasta que todos hayan aportado su maximo */
        #pragma omp barrier

        printf("Hilo %d: mi maximo %d, global %ld\n", id, mine, max_local);
    }

    printf("suma = %ld (esperado %d)\n", sum, N * (N + 1) / 2);
    printf("maximo = %ld (esperado %d)\n", max_local, N);
    printf("tiempo = %f s\n", omp_get_wtime() - t0);
    return 0;
}

/*
Salida:
Equipo de 4 hilos
Hilo 2: mi maximo 999, global 1000
Hilo 0: mi maximo 997, global 1000
Hilo 1: mi maximo 998, global 1000
Hilo 3: mi maximo 1000, global 1000
suma = 500500 (esperado 500500)
maximo = 1000 (esperado 1000)
tiempo = 0.000164 s
*/