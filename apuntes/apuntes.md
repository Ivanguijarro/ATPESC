# Sintaxis básica
## Direcotivas del compilador

```c
# pragma omp construct [clause [clause]]
```
## Ejemplo

```c
#pragma omp parallel private(x){

}
```
## Prototipos de funciones y tipos

```c
#include <omp.h>
```

___

# Compilación en OpenMP

```sh
gcc -fopenmp programa.c -o cosa && ./cosa
```