/*
 * Problema 5.3 (resuelto) - Capítulo 5, "Problemas básicos"
 * Página 103
 *
 * Enunciado:
 *   Escribir y analízar la complejidad del método de ordenación por
 *   selección.
 *
 * Complejidad (según el libro): siempre n-1 intercambios, O(n); el número
 *   de comparaciones es O(n^2) y no depende de la disposición inicial.
 *
 * El libro solo da la función. Se añade un main de prueba (AÑADIDO).
 * Correcciones (el código del libro no compila):
 *   - "if (A[j] > A[jmax]" le faltaba el paréntesis de cierre.
 *   - "A[i] = A[jmax]);" tenía un paréntesis de más.
 */
#include <stdio.h>

/* En cada pasada busca el mayor de A[0..i] y lo lleva a la posición i:
   primero a n-1, luego a n-2, ..., hasta la 1. */
void OrdenarSeleccion(float A[], int n)
{
    int i, j;   /* i: posición que se llena; j: recorre A[0..i] */
    int jmax;   /* posición del mayor encontrado */
    float Aux;  /* temporal para el intercambio */
    for (i = n - 1; i >= 1; i--)
    {
        jmax = 0;
        for (j = 0; j <= i; j++)
            if (A[j] > A[jmax])   /* CORRECCIÓN: faltaba ')' */
                jmax = j;
        Aux = A[i];               /* A[jmax] tiene la clave mayor */
        A[i] = A[jmax];           /* CORRECCIÓN: sobraba ')' */
        A[jmax] = Aux;
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[] = {5, 3, 8, 1, 9, 2, 7};   /* datos de prueba */
    int n = 7, i;
    OrdenarSeleccion(A, n);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
