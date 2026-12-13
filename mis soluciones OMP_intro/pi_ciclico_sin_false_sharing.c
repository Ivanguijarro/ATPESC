/*
La idea es eliminar el flase sharing, para eso se pueden usa #pragma critical dentro de la región paralela, ya que la misma operación la realiza cada hilo en orden.

sum pasa a ser un escalar de nuevo, así cada hilo acumula en su variable privada. Sum se declara dentro de la región paralela, así que hay un sum distinto por hilo, en la pila de cada uno. Las pilas de los hilos están separadas en memoria, así que esas variables no caen en la misma línea de caché.
*/
#include <stdio.h>
#include <omp.h>
static long num_steps = 100000000;
double step;
#define NUM_THREADS 2
int main ()
{
	  int nthreads;
	  double pi = 0.0;
	  
	  step = 1.0/(double)num_steps;
	  omp_set_num_threads(NUM_THREADS);
	  
	  #pragma omp parallel
	  {
		int id, nthrds;
		double sum = 0.0;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads(); 
		if (id == 0) nthreads = nthrds; 

		for (int i = id;i < num_steps; i = i+nthrds){
			double x = (i+0.5)*step;
			sum += 4.0/(1.0+x*x);
		}
		#pragma omp critical
		pi += sum * step;
	  }
}




