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
#define PAD 8 // se asume línea de caché L1 de 64 bytes 
int main ()
{
	int nthreads;
	double pi, sum[NUM_THREADS][PAD]; // un parcial por hilo


	step = 1.0/(double)num_steps;
	omp_set_num_threads(NUM_THREADS);

	#pragma omp parallel
	{
		int id, nthrds;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads(); 

		if (id == 0) nthreads = nthrds; 

		sum[id][0] = 0.0;
		for (int i = id;i < num_steps; i = i+nthrds){
			double x = (i+0.5)*step;
			sum[id][0] += 4.0/(1.0+x*x);
		}
		/*
			O utilizar una variable local:

		double s = 0.0;                // privada
		for (int i = id; i < num_steps; i += nthrds) {
			double x = (i+0.5)*step;
			s += 4.0/(1.0+x*x);
		}
		sum[id] = s; // una única escritura compartida
		*/
	}

	pi=0.0;
	for (int i=0; i<nthreads;i++)
	pi += sum[i][0] * step;

}	  


