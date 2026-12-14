/*
 * Problema 3.4 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Páginas 41-42
 *
 * Enunciado:
 *   Escribir un programa C que lea la dimensión n de una matriz cuadrada,
 *   genere aleatoriamente los valores enteros de la matriz y decida si la
 *   matriz es simétrica dos, presentando los resultados en pantalla.
 *   (Según el análisis del libro: una matriz es simétrica dos si
 *    a[i][j] = a[j][i] + 2 para i < j.)
 *
 * Cambios de portabilidad respecto al libro:
 *   - randomize() y random(N) -> srand(time(NULL)) y rand() % N.
 *   - "\n\ matriz": "\ " no es una secuencia de escape válida; se usa "\n matriz".
 */
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define N 8   /* dimensión máxima de la matriz y tope de los valores aleatorios */

void generaAleatoriamenteMat(int a[][N], int n);
int EsSimetricaDos(int a[][N], int n);
void EscribeMatriz(int a[][N], int n);

int main(void)
{
    int a[N][N];   /* matriz; solo se usa la parte n x n */
    int n;         /* dimensión elegida por el usuario (2..N) */
    int EsSimDos;  /* 1 si la matriz es simétrica dos */

    srand((unsigned) time(NULL));   /* CAMBIO: antes randomize() */
    /* Se repite la pregunta hasta que n esté en el rango válido. */
    do
    {
        printf("\nTamaño de cada dimensión de la matriz, máximo %d: ", N);
        scanf("%d", &n);
    } while (n < 2 || n > N);

    generaAleatoriamenteMat(a, n);
    EsSimDos = EsSimetricaDos(a, n);
    if (EsSimDos)
        puts("\n matriz simétrica dos.\n");      /* CAMBIO: antes "\n\ matriz" */
    else
        puts("\n No matriz simétrica dos.\n");   /* CAMBIO: antes "\n\ No" */
    EscribeMatriz(a, n);
    return 0;
}

/* Rellena la matriz n x n con valores aleatorios entre 0 y N-1. */
void generaAleatoriamenteMat(int a[][N], int n)
{
    int i, j;   /* fila y columna */
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            a[i][j] = rand() % N;   /* CAMBIO: antes random(N) */
}

/* Devuelve 1 si a[i][j] == a[j][i] + 2 para todo i < j. */
int EsSimetricaDos(int a[][N], int n)
{
    int i, j;          /* fila y columna */
    int esSimetrica;   /* se pone a 0 en el primer par que no cumple */
    /* Solo se recorre el triángulo superior (j > i); se sale al primer fallo. */
    for (esSimetrica = 1, i = 0; i < n - 1 && esSimetrica; i++)
    {
        for (j = i + 1; j < n && esSimetrica; j++)
            if (a[i][j] != a[j][i] + 2)
                esSimetrica = 0;
    }
    return esSimetrica;
}

/* Escribe la matriz n x n, una fila por línea. */
void EscribeMatriz(int a[][N], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }
}
