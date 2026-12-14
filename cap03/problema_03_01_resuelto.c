/*
 * Problema 3.1 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Página 39
 *
 * Enunciado:
 *   Escriba un programa que genere aleatoriamente el número de elementos a
 *   almacenar en un vector de enteros, lo rellene aleatoriamente y lo presente
 *   de tal forma que se presenten 10 números por línea.
 *
 * Cambios de portabilidad respecto al libro:
 *   - randomize() y random(n) (Turbo C) -> srand(time(NULL)) y rand() % n.
 *   - void main(void) -> int main(void) con return 0.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>   /* time(), semilla para srand (reemplaza a randomize) */

#define Max 30      /* tamaño máximo del vector y tope de los valores aleatorios */

void Escribe(int A[], int n);
void Rellena(int A[], int *n);

/* Muestra los n elementos de A, 10 por línea. */
void Escribe(int A[], int n)
{
    int i;  /* índice del elemento que se escribe */
    for (i = 0; i < n; i++)
        /* (i+1) % 10 == 0 en el 10.º, 20.º, ... elemento: ahí se salta de línea */
        if ((i + 1) % 10 == 0)
            printf("%7d\n", A[i]);
        else
            printf("%7d", A[i]);
}

/* Elige al azar la cantidad n de elementos (0..Max-1) y rellena A.
   n se recibe por puntero porque la función debe devolver su valor. */
void Rellena(int A[], int *n)
{
    int i;  /* posición que se rellena */
    srand((unsigned) time(NULL));   /* CAMBIO: antes randomize() */
    *n = rand() % Max;              /* CAMBIO: antes random(Max); puede valer 0 */
    for (i = 0; i < (*n); i++)
        A[i] = rand() % Max;        /* CAMBIO: antes random(Max) */
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    int a[Max];  /* vector de datos */
    int n;       /* cantidad de elementos realmente usados */

    Rellena(a, &n);
    printf(" datos almacenados aleatoriamente en el vector\n");
    Escribe(a, n);
    printf("\n");   /* AÑADIDO: cierra la última línea si no quedó completa */
    return 0;
}
