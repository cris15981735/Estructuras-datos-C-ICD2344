/*
 * Problema 5.15 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Páginas 113-114
 *
 * Enunciado:
 *   Escribir y analizar una función recursiva que implemente el método de
 *   ordenación rápida QuickSort para ordenar un array de n elementos.
 *
 * Complejidad (según el libro): cada nivel de recursión hace O(n)
 *   operaciones. Con particiones equilibradas hay unos log2(n) niveles:
 *   O(n log2 n) en el caso medio. Con particiones muy desequilibradas hay n
 *   niveles: O(n^2) en el peor caso.
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 * Correcciones:
 *   - El parámetro "float a[n]" usa una n que no existe: se usa float a[].
 *   - Se quita el ';' que seguía a la llave de cierre de la función.
 */
#include <stdio.h>

/* Ordena a[iz..de]. Toma como pivote X el elemento central; avanza i
   desde la izquierda mientras a[i] < X y retrocede j desde la derecha
   mientras a[j] > X; intercambia y sigue hasta que i y j se cruzan.
   Entonces a[iz..j] <= X <= a[i..de] y cada parte se ordena por separado. */
void OrdenaQuickSort(float a[], int iz, int de)   /* CORRECCIÓN: antes a[n] */
{
    int i, j;     /* índices que avanzan desde cada extremo */
    float X, W;   /* X: pivote; W: temporal para el intercambio */
    i = iz;
    j = de;
    X = a[(iz + de) / 2];
    do
    {
        while (a[i] < X)
            i++;
        while (X < a[j])
            j--;
        if (i <= j)
        {
            W = a[i];
            a[i] = a[j];
            a[j] = W;
            i++;
            j--;
        }
    } while (i <= j);
    if (iz < j)
        OrdenaQuickSort(a, iz, j);
    if (i < de)
        OrdenaQuickSort(a, i, de);
}   /* CORRECCIÓN: sin ';' */

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    OrdenaQuickSort(A, 0, n - 1);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
