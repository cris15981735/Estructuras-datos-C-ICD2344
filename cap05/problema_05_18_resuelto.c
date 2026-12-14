/*
 * Problema 5.18 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Páginas 117-118
 *
 * Enunciado:
 *   Escribir y analizar el método de ordenación "merge sort" de un vector de
 *   n elementos.
 *
 * Complejidad (según el libro): dos llamadas recursivas sobre mitades y una
 *   mezcla lineal: T(n) = n + 2T(n/2) si n > 1 y 1 en otro caso. Expandiendo,
 *   T(n) = n + n + ... + n (log2(n) veces) = n log2(n): O(n log n).
 *
 * El libro solo da las funciones. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

#define M 20                /* tamaño máximo (del array auxiliar) */
#define Telemento float     /* tipo de los elementos */

void MezclaLista(Telemento a[], int Izq, int Centro, int Der);

/* Ordena a[Izq..Der]: parte por el centro, ordena cada mitad y las mezcla.
   Con 0 o 1 elementos (Izq >= Der) ya está ordenado. */
void MergeSort(Telemento a[], int Izq, int Der)
{
    int Centro;   /* último índice de la mitad izquierda */
    if (Izq < Der)
    {
        Centro = (Izq + Der) / 2;
        MergeSort(a, Izq, Centro);
        MergeSort(a, Centro + 1, Der);
        MezclaLista(a, Izq, Centro, Der);
    }
}

/* Mezcla las mitades ordenadas a[Izq..Centro] y a[Centro+1..Der] en
   Temporal y la copia de vuelta. Usa <= para que sea estable. */
void MezclaLista(Telemento a[], int Izq, int Centro, int Der)
{
    Telemento Temporal[M];   /* array auxiliar (mismos índices que a) */
    int i, j, k;             /* i: mitad izquierda; j: derecha; k: Temporal */
    i = k = Izq;
    j = Centro + 1;
    /* bucle de mezcla: toma siempre el menor de los dos frentes */
    while (i <= Centro && j <= Der)
    {
        if (a[i] <= a[j])
            Temporal[k++] = a[i++];
        else
            Temporal[k++] = a[j++];
    }
    /* mueve los elementos que quedan de la sublista no agotada */
    while (i <= Centro)
        Temporal[k++] = a[i++];
    while (j <= Der)
        Temporal[k++] = a[j++];
    /* copia de Temporal[] al array a[] */
    for (k = Izq; k <= Der; k++)
        a[k] = Temporal[k];
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    Telemento A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    MergeSort(A, 0, n - 1);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
