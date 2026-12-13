/*
   Copia de pi_ciclico.c con el OTRO reparto SPMD de Tim Mattson: por BLOQUES.

   pi_ciclico.c:   el hilo id hace las iteraciones id, id+nthrds, id+2*nthrds...
   pi_bloques.c:     el hilo id recibe UN trozo contiguo [istart, iend).

   Idea (lo que dice Tim): dividir el número de iteraciones entre el número
   de hilos para obtener el tamaño de bloque, y con eso calcular dónde
   empieza y dónde acaba el bloque de cada hilo.
*/
#include <stdio.h>
#include <omp.h>
static long num_steps = 100000000;
double step;
#define NUM_THREADS 2
int main ()
{
	  int nthreads;
	  double pi, sum[NUM_THREADS]; // un parcial por hilo, igual que en pi_ciclico.c
	  double start_time, run_time;

	  step = 1.0/(double)num_steps;
	  omp_set_num_threads(NUM_THREADS);

	  start_time = omp_get_wtime();

	  #pragma omp parallel
	  {
		int id, nthrds;
		long istart, iend;
		double x;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads();

		if (id == 0) nthreads = nthrds;

		/*
			Truco 2, distribución de iteraciones por número de hilos	
			
			Bloque del hilo id: [istart, iend). Con num_steps = 100, nthrds = 4:
			   id 0 -> [0,25)   id 1 -> [25,50)   id 2 -> [50,75)   id 3 -> [75,100)
			Multiplicar ANTES de dividir reparte bien el resto cuando num_steps no es múltiplo de nthrds (los bloques difieren como mucho en 1 iteración, no hace falta un caso especial para el último hilo).

			El resto, si hay, se reparte entre varios hilos
		*/ 
		istart = id * num_steps / nthrds; 		//  0, 25, 50, 75
		iend   = (id + 1) * num_steps / nthrds; // 25, 50, 75, 100

		sum[id] = 0.0;
		for (int i = istart; i < iend; i++){
			x = (i+0.5)*step;
			sum[id] += 4.0/(1.0+x*x);
		}
	  }
	  
	  pi=0.0;
	  for (int i=0; i<nthreads;i++)	
	  	pi += sum[i] * step;
	  
	  run_time = omp_get_wtime() - start_time;
	  printf("pi con %ld pasos es %.12f en %f segundos\n", num_steps, pi, run_time);
}
