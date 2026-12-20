/*
 * Problema 16.11 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Página 389
 *
 * Enunciado:
 *   Escribir una función que calcule la matriz de caminos de un grafo G.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 389),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * La matriz de adyacencia es de tipo lógico y los productos y las sumas son productos y sumas lógicos, es decir and y or. La
 * matriz de caminos es la que obtiene la función suma.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

#include <stdio.h>

#define n 5                    /* número de vértices */

/* Producto lógico: C[i][j] es 1 si existe m con A[i][m] y B[m][j]
   (el producto es "y" y la suma es "o"). */
void Producto(int A[n][n], int B[n][n], int C[n][n])
{
    int i, j, k;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
        {
            C[i][j] = 0;
            for (k = 0; k < n && !C[i][j]; k++)
                C[i][j] = A[i][k] && B[k][j];
        }
}

/* Matriz de caminos P = A o A^2 o ... o A^n. Basta llegar a n porque un
   camino entre dos vértices nunca necesita más de n arcos. Pot guarda la
   potencia lógica A^p de cada paso. */
void suma(int A[n][n], int P[n][n])
{
    int Pot[n][n], Aux[n][n];
    int i, j, p;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            P[i][j] = Pot[i][j] = A[i][j];
    for (p = 2; p <= n; p++)
    {
        Producto(Pot, A, Aux);
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
            {
                Pot[i][j] = Aux[i][j];
                P[i][j] = P[i][j] || Pot[i][j];
            }
    }
}

void Escribe(int M[n][n])
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%2d", M[i][j]);
        printf("\n");
    }
}

/* AÑADIDO: grafo dirigido de prueba 0->1, 1->2, 2->0, 3->4 */
int main(void)
{
    int A[n][n] = {{0, 1, 0, 0, 0},
                   {0, 0, 1, 0, 0},
                   {1, 0, 0, 0, 0},
                   {0, 0, 0, 0, 1},
                   {0, 0, 0, 0, 0}};
    int P[n][n];
    suma(A, P);
    puts("Matriz de caminos:");
    Escribe(P);
    return 0;
}
