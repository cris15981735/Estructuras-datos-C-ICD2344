/*
 * Problema 3.3 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Páginas 40-41
 *
 * Enunciado:
 *   Escribir un programa que lea en un array 5 números enteros, los presente en
 *   pantalla y esciba la suma de los elementos que sean negativos.
 */
#include <stdio.h>

#define MAX 5   /* cantidad de números que se leen */

int main(void)
{
    int A[MAX];            /* números leídos */
    int i;                 /* índice de recorrido */
    int sumanegativos = 0; /* acumulador de los valores < 0 */

    /* Lectura */
    for (i = 0; i < MAX; i++)
    {
        printf(" introduzca el número: %d ", i + 1);
        scanf("%d", &A[i]);
    }

    /* Presentación */
    printf("\n Lista de números: ");
    for (i = 0; i < MAX; i++)
    {
        printf("%5d", A[i]);
    }

    /* Suma de negativos */
    for (i = 0; i < MAX; i++)
    {
        if (A[i] < 0)
            sumanegativos += A[i];
    }
    printf("\nLa suma de los números negativos es %d\n", sumanegativos);
    return 0;
}
