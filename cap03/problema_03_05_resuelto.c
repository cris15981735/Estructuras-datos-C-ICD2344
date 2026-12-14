/*
 * Problema 3.5 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Páginas 42-43
 *
 * Enunciado:
 *   Escribir un programa C que reciba como parámetro una matriz cuadrada y
 *   retorne la suma de cada uno de los elementos de cada fila y cada columna.
 *
 * El libro solo da la función y supone una constante N con 0 < n <= N.
 * Se añaden N y un main de prueba (marcados AÑADIDO).
 */
#include <stdio.h>

#define N 4   /* AÑADIDO: el libro supone N declarada previamente */

/* Devuelve en Fila[i] la suma de la fila i y en Columna[j] la de la columna j.
   Los resultados salen por los arrays, que en C se pasan por dirección. */
void CalculaSumaFilasColumnas(int a[][N], int n, int Fila[], int Columna[])
{
    int i, j;   /* fila y columna */
    for (i = 0; i < n; i++)
    {
        /* cálculo de la suma de cada una de las filas */
        Fila[i] = 0;
        for (j = 0; j < n; j++)
            Fila[i] += a[i][j];
    }
    for (j = 0; j < n; j++)
    {
        /* cálculo de la suma de cada una de las columnas */
        Columna[j] = 0;
        for (i = 0; i < n; i++)
            Columna[j] += a[i][j];
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    int a[N][N] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};  /* se usa la parte 3x3 */
    int Fila[N], Columna[N];   /* sumas por fila y por columna */
    int n = 3;                 /* dimensión usada */
    int k;                     /* índice para mostrar resultados */

    CalculaSumaFilasColumnas(a, n, Fila, Columna);
    for (k = 0; k < n; k++)
        printf("Fila %d: %d   Columna %d: %d\n", k, Fila[k], k, Columna[k]);
    return 0;
}
