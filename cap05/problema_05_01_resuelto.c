/*
 * Problema 5.1 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 101-102
 *
 * Enunciado:
 *   Escribir y analizar la complejidad del método de búsqueda secuencial.
 *
 * Complejidad (según el libro): mejor caso 1 comparación (primer elemento);
 *   peor caso n comparaciones; caso medio n/2. T(n) = SUMA(i=1..n) 1, O(n).
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 */
#include <stdio.h>

/* Recorre A de izquierda a derecha. Devuelve la posición de la primera
   aparición de x, o -1 si no está. */
int BusquedaSecuencial(float A[], int n, float x)
{
    int i;         /* posición que se examina */
    int Enc = 0;   /* 1 cuando se encuentra x */
    i = 0;
    while ((i < n) && (!Enc))
        if (A[i] == x)
            Enc = 1;
        else
            i++;
    if (!Enc)
        return (-1);
    else
        return (i);
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {4, 8, 15, 16, 23, 42};   /* datos de prueba */
    printf("buscar 23 -> %d (esperado 4)\n", BusquedaSecuencial(A, 6, 23));
    printf("buscar 7  -> %d (esperado -1)\n", BusquedaSecuencial(A, 6, 7));
    return 0;
}
