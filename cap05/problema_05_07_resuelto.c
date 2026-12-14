/*
 * Problema 5.7 (resuelto) - Capítulo 5, "Problemas básicos"
 * Páginas 106-107
 *
 * Enunciado:
 *   Codifique en C el método de ordenación Shell.
 *
 * El libro solo da la función y supone una constante max declarada.
 * Se añaden max y un main de prueba (marcados AÑADIDO).
 */
#include <stdio.h>

#define max 100   /* AÑADIDO: el libro usa max sin declararla */

/* Compara elementos separados por "salto". El salto se divide por 2 en
   cada etapa; en cada etapa se repiten pasadas hasta que no haya
   intercambios. Con salto 1 es una burbuja sobre datos casi ordenados. */
void Shell(int n, float A[max])
{
    int salto;      /* distancia entre los elementos comparados */
    int k, j;       /* j y k = j + salto: par que se compara */
    int ordenado;   /* 1 si en la pasada no hubo intercambios */
    float aux;      /* temporal para el intercambio */
    salto = n;
    while (salto > 1)
    {
        salto = salto / 2;
        do
        {
            ordenado = 1;
            for (j = 0; j <= n - 1 - salto; j++)
            {
                k = j + salto;
                if (A[j] > A[k])
                {
                    aux = A[j];
                    A[j] = A[k];
                    A[k] = aux;
                    ordenado = 0;
                }
            }
        } while (!ordenado);
    }
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float A[max] = {5, 3, 8, 1, 9, 2, 7};   /* tamaño max, como pide Shell */
    int n = 7, i;
    Shell(n, A);
    for (i = 0; i < n; i++)
        printf("%.0f ", A[i]);
    printf("(esperado 1 2 3 5 7 8 9)\n");
    return 0;
}
