/*

This program will numerically compute the integral of

                  4/(1+x*x) 
				  
from 0 to 1.  The value of this integral is pi -- which 
is great since it gives us an easy way to check the answer.

The is the original sequential program.  It uses the timer
from the OpenMP runtime library

History: Written by Tim Mattson, 11/99.

*/
#include <stdio.h>
#include <omp.h>
static long num_steps = 100000000;
double step;
#define NUM_THREADS 2
int main ()
{
	  int i, nthreads;
	  double pi, sum[NUM_THREADS]; // sum pasa de un escalar a una matriz para evitar la condición de carrera
	  step = 1.0/(double)num_steps;
	  omp_set_num_threads(NUM_THREADS);
	  
	  #pragma omp parallel
	  {
		int i, id, nthrds;
		double x;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads();

		// el hilo rank == 0 copia el número de hilos al valor global para asegurarnos de que multiples hilos escribiendo en la misma dirección no tengan conflictos
		if (id == 0) nthreads = nthrds; 
			
		for (i = id, sum[id] = 0.0;i < num_steps; i = i+nthrds){
			x = (i-0.5)*step;
			sum[id] += 4.0/(1.0+x*x);
		}
	  }
	  
	  for (i=0, pi=0.0; i<nthreads;i++)
	  	pi += sum[i] * step;

	printf("pi con %ld pasos es %.12f en %f segundos\n", num_steps, pi, run_time);
}	  

/*
	1. sum pasa de escalar a array(sum[NUM_THREADS])
	Cada hilo acumula en su posición sum[id], así que nadie pisa a nadie. Al final, en serie se juntan los parciales (expansión de escalar)
	
	2. i, x, id y nthrds se declaran en la región paralela: así son privadas. step, sum y nthreads son compartidas

	3. i = id; i += nthrds -> reparto cíclico.
	Con 2 hilos el rank 0 hace las iteraciones 0, 2, 4... y el 1 hace las 1, 3, 5... Se cubran todas sin solaparse. Como cada iteración cuesta lo mismo, un reparto por bloques tambień valdría.

	4. La suma final va fuera de la región paralela. Al cerrar el parallel hay una barrera implícita, que garantiza que todos los parciales terminan.


*/



