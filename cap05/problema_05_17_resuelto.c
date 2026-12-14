/*
 * Problema 5.17 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Páginas 116-117
 *
 * Enunciado:
 *   Escribir una función que realice la ordenación interna de un vector de n
 *   elementos, por el método Shell mediante la técnica de inserción lineal.
 *
 * El libro solo da la función y supone una constante max declarada.
 * Se añaden max y un main de prueba (marcados AÑADIDO).
 */
#include <stdio.h>

#define max 100   /* AÑADIDO: el libro usa max sin declararla */

/* Los elementos a distancia "salto" forman sublistas; cada una se ordena
   por inserción lineal. El salto empieza en n/2 y se divide por 2 hasta 1;
   con salto 1 queda una sola lista, ya casi ordenada. */
void Shell(int n, float A[max])
{
    int i;       /* último elemento de la sublista que se está insertando */
    int j, k;    /* j y k = j + salto: par que se compara hacia atrás */
    int salto;   /* distancia entre elementos de una misma sublista */
    float aux;   /* temporal para el intercambio */
    salto = n / 2;
    while (salto > 0)
    {
        for (i = salto; i < n; i++)
        {
            j = i - salto;
            /* inserción lineal en la sublista que termina en i */
            while (j >= 0)
            {
                k = j + salto;
                if (A[j] <= A[k])
                    j = -1;   /* ya está en su sitio: corta la búsqueda */
                else
                {
                    aux = A[j];   /* intercambio y sigue hacia atrás */
                    A[j] = A[k];
                    A[k] = aux;
                    j = j - salto;
                }
            }
        }
        salto = salto / 2;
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
