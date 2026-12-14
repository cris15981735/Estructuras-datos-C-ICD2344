/*
 * Problema 5.2 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 102-103
 *
 * Enunciado:
 *   Escribir y analizar la complejidad del método de búsqueda binaria.
 *
 * Complejidad (según el libro): cada comparación descarta la mitad del
 *   array; si n ~ 2^k hay k o k+1 divisiones (k = log2 n).
 *   T(n) = SUMA(i=1..log n) 1 = log2(n): O(log2 n) en el peor caso y en el
 *   medio; O(1) en el mejor.
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

/* A debe estar ordenado crecientemente. Devuelve una posición de x o -1. */
int BusquedaBinaria(float A[], int n, float x)
{
    int Izq, Der;   /* extremos del intervalo donde aún puede estar x */
    int Centro;     /* punto medio del intervalo */
    int Enc = 0;    /* 1 cuando se encuentra x */
    Izq = 0;
    Der = n - 1;
    /* Termina al encontrarlo o cuando los índices se cruzan (intervalo vacío). */
    while ((!Enc) && (Izq <= Der))
    {
        Centro = (Izq + Der) / 2;
        if (A[Centro] == x)
            Enc = 1;
        else if (A[Centro] < x)
            Izq = Centro + 1;   /* x solo puede estar a la derecha */
        else
            Der = Centro - 1;   /* x solo puede estar a la izquierda */
    }
    if (Enc)
        return (Centro);
    else
        return (-1);
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {4, 8, 15, 16, 23, 42};   /* datos ordenados */
    printf("buscar 23 -> %d (esperado 4)\n", BusquedaBinaria(A, 6, 23));
    printf("buscar 7  -> %d (esperado -1)\n", BusquedaBinaria(A, 6, 7));
    return 0;
}
