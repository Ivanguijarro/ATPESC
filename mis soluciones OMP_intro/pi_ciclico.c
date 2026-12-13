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
	  int nthreads;
	  double pi, sum[NUM_THREADS]; // un parcial por hilo
	  
	  step = 1.0/(double)num_steps;
	  omp_set_num_threads(NUM_THREADS);
	  
	  #pragma omp parallel
	  {
		int id, nthrds;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads(); 
	
		/*
			si se intentara guardar sobre nthreads directamente provocaría una condición de carrera, porque multiples hilos están llamando a omp_get_num_threads() y escribiendo al mismo tiempo en una variable compartida. Es mejor que cada hilo tenga su copia local y luego se le pase el valor a la variable compartida a través de uno de los hilos (normalmente rank 0). Si omp_get_num_threads() se llamada desde fuera de la región paralela devolvería 1. 
			
			De esta manera también se asegura de que los parciales que hay en sum coinciden con el NUM_THREADS, ya que omp_set_num_threads() es una petición y el sistema puede dar menos hilos. 

			Es una práctica común en el estilo SPMD, donde se reparten las iteraciones a mano con id y el número de hilos. Es el patrón de Tim Mattson para los tutoriales.
		*/
		
		if (id == 0) nthreads = nthrds; 

		/*
		Alternativa:
		#pragma omp single
		nthreads = nthrds;

		Con single lo ejecuta un solo hilo, el que sea, y al final hay una barrera implícita. Con el if no hay barrera, pero ahí tampoco es necesaria. 
		*/
		
		// Truco, distribución cíclica: Si hay 10 hilos, el primero hace la 0, 10, 20...
		sum[id] = 0.0;
		for (int i = id;i < num_steps; i = i+nthrds){
			double x = (i+0.5)*step;
			sum[id] += 4.0/(1.0+x*x);
		}
	  }
	  
	  pi=0.0;
	  for (int i=0; i<nthreads;i++)
	  	pi += sum[i] * step;

}	  

/*
	1. sum pasa de escalar a array(sum[NUM_THREADS])
	Cada hilo acumula en su posición sum[id], así que nadie pisa a nadie. Al final, en serie se juntan los parciales (expansión de escalar)
	
	2. i, x, id y nthrds se declaran en la región paralela: así son privadas. step, sum y nthreads son compartidas

	3. i = id; i += nthrds -> reparto cíclico.
	Con 2 hilos el rank 0 hace las iteraciones 0, 2, 4... y el 1 hace las 1, 3, 5... Se cubren todas sin solaparse. Como cada iteración cuesta lo mismo, un reparto por bloques también valdría.

	4. La suma final va fuera de la región paralela. Al cerrar el parallel hay una barrera implícita, que garantiza que todos los parciales terminan.
*/



