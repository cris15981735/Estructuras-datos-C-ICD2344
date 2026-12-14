/*
 * Problema 3.6 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Páginas 43-44
 *
 * Enunciado:
 *   Escribir una función que genere el triángulo de Tartaglia y otra que lo
 *   escriba.
 *                 1
 *               1   1
 *             1   2   1
 *           1   3   3   1
 *         1   4   6   4   1
 *
 * El libro solo da las dos funciones y supone una constante N declarada.
 * Se añaden N y un main de prueba (marcados AÑADIDO).
 */
#include <stdio.h>

#define N 10   /* AÑADIDO: orden máximo del triángulo */

/* Guarda en a las n primeras filas del triángulo de Tartaglia.
   Solo se usa la parte j <= i (triángulo inferior). */
void TrianguloTartaglia(int a[][N], int n)
{
    int i, j;   /* fila y columna */
    for (i = 0; i < n; i++)
        for (j = 0; j <= i; j++)
            /* bordes valen 1; el resto es la suma de los dos de arriba */
            if (j == 0 || j == i)
                a[i][j] = 1;
            else
                a[i][j] = a[i - 1][j - 1] + a[i - 1][j];
}

/* Escribe las n primeras filas del triángulo guardado en a. */
void escribeTrianguloTartaglia(int a[][N], int n)
{
    int i, j;
    printf(" Triangulo de Tartaglia de orden %d\n", n);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j <= i; j++)
            printf("%4d", a[i][j]);
        printf(" \n");
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    int a[N][N];   /* triángulo */
    TrianguloTartaglia(a, 5);
    escribeTrianguloTartaglia(a, 5);
    return 0;
}
