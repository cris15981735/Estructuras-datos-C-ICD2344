/*
 * Problema 5.6 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 105-106
 *
 * Enunciado:
 *   Escribir y analizar la complejidad del método de ordenación por
 *   inserción binaria.
 *
 * Complejidad (según el libro): mismos movimientos que la inserción lineal,
 *   n(n-1)/2, O(n^2); comparaciones SUMA(i=1..n-1) log2(i) ~ n log2(n).
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

/* Como la inserción lineal, pero la posición de A[i] dentro de A[0..i-1]
   se busca por bisección. Al salir del while, p es el lugar de inserción. */
void Insercionbinaria(int n, float A[])
{
    int i, j;      /* i: elemento a insertar; j: desplazamiento */
    int p, u, c;   /* primero, último y centro del intervalo de búsqueda */
    float aux;     /* copia de A[i] */
    for (i = 1; i < n; i++)
    {
        aux = A[i];
        p = 0;
        u = i - 1;
        while (p <= u)
        {
            c = (p + u) / 2;
            if (A[c] > aux)
                u = c - 1;
            else
                p = c + 1;   /* con iguales va a la derecha: es estable */
        }
        for (j = i - 1; j >= p; j--)
            A[j + 1] = A[j];
        A[p] = aux;
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    Insercionbinaria(n, A);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
