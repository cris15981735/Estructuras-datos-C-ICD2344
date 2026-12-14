/*
 * Problema 5.4 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 103-104
 *
 * Enunciado:
 *   Escribir y analízar la complejidad del método de ordenación por burbuja.
 *
 * Complejidad (según el libro): en la pasada i hay n-i comparaciones y a lo
 *   más n-i intercambios; en el peor caso (n-1) + ... + 1 = n(n-1)/2, O(n^2).
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

/* Compara elementos consecutivos y los intercambia si están desordenados.
   Tras la pasada i, el mayor de los que quedan está en n-1-i, por eso el
   bucle interno se acorta en cada pasada. */
void Burbuja(int n, float A[])
{
    int i, j;    /* i: pasada; j: par (j, j+1) que se compara */
    float aux;   /* temporal para el intercambio */
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (A[j] > A[j + 1])
            {
                aux = A[j];
                A[j] = A[j + 1];
                A[j + 1] = aux;
            }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    Burbuja(n, A);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
