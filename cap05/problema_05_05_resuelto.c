/*
 * Problema 5.5 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 104-105
 *
 * Enunciado:
 *   Escribir y analizar la complejidad del método de ordenación por
 *   inserción lineal.
 *
 * Complejidad (según el libro): en el peor caso 1 + 2 + ... + (n-1) =
 *   n(n-1)/2 comparaciones y otros tantos movimientos: O(n^2).
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

/* A[0..i-1] ya está ordenado; A[i] se inserta en su sitio buscando hacia
   la izquierda y corriendo una posición a la derecha los mayores. */
void Insercionlineal(int n, float A[])
{
    int i, j;               /* i: elemento a insertar; j: posición que se compara */
    int enc;                /* verdadero cuando se halla el hueco */
    int falso, verdadero;   /* constantes lógicas del libro */
    float aux;              /* copia de A[i]: su casilla se sobrescribe */
    falso = 0;
    verdadero = 1;
    for (i = 1; i < n; i++)
    {
        aux = A[i];
        j = i - 1;
        enc = falso;
        while ((j >= 0) && !enc)
            if (A[j] > aux)
            {
                A[j + 1] = A[j];
                j--;
            }
            else
                enc = verdadero;
        A[j + 1] = aux;
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    Insercionlineal(n, A);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
