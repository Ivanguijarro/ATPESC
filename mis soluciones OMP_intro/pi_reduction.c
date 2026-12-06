#include <stdio.h>
#include <omp.h>

static long num_steps = 100000000;
double step;
#define NUM_THREADS 2

int main(void)
{
    int i;
    double x, pi, sum = 0.0;
    double start_time, run_time;

    step = 1.0 / (double) num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum) num_threads(NUM_THREADS)
    for (i = 0; i < num_steps; i++) {
        x = (i+0.5)*step;
        sum += 4.0/(1.0+x*x);
    }

    pi = step * sum;
    run_time = omp_get_wtime() - start_time;
    printf("pi con %ld pasos es %.12f en %f segundos\n", num_steps, pi, run_time);
    return 0;
}