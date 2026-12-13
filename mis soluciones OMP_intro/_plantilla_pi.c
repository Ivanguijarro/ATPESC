#include <stdio.h>
#include <omp.h>
static long num_steps = 100000000;
double step;
#define NUM_THREADS 2
int main ()
{
	  int nthreads;
	  double pi, sum[NUM_THREADS];
	  
	  step = 1.0/(double)num_steps;
	  omp_set_num_threads(NUM_THREADS);
	  
	  #pragma omp parallel
	  {
		int id, nthrds;
		id = omp_get_thread_num();
		nthrds = omp_get_num_threads(); 
		if (id == 0) nthreads = nthrds; 
		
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


