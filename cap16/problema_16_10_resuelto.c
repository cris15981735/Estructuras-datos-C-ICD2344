/*
 * Problema 16.10 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 388-389
 *
 * Enunciado:
 *   Escribir una función que reciba como parámetro la matriz de adyacencia
 *   de un grafo y devuelva el número de caminos de longitud k que hay entre
 *   cualquier par de vértices.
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
 * Para resolver el problema basta con calcular la matriz A^k, ya que esta matriz como se sabe (véase la teoría) contiene el resul-
 * tado pedido, siempre y cuando la matriz A de adyacencia tenga como valores 1 si están conectados los vértices correspon-
 * dientes con un arco y cero si no lo están. La función ProductoK_esimo devuelve en Ak la matriz que contiene el número de
 * caminos de longitud k entre cualquier par de vértices.
 *
 * Codificación (Se encuentra en la página Web)
 */

#include <stdio.h>

#define n 5                    /* número de vértices */

/* C = A * B (producto de matrices n x n) */
void Producto(int A[n][n], int B[n][n], int C[n][n])
{
    int i, j, k;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
        {
            C[i][j] = 0;
            for (k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
}

/* Ak = A^k (k >= 1). Si A tiene 1 donde hay arco y 0 donde no, Ak[i][j]
   es el número de caminos de longitud k de i a j: cada producto suma, por
   cada vértice intermedio m, los caminos de i a m por los arcos de m a j. */
void ProductoK_esimo(int A[n][n], int k, int Ak[n][n])
{
    int Aux[n][n];             /* resultado parcial */
    int i, j, p;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            Ak[i][j] = A[i][j];
    for (p = 2; p <= k; p++)
    {
        Producto(Ak, A, Aux);
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                Ak[i][j] = Aux[i][j];
    }
}

void Escribe(int M[n][n])
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%4d", M[i][j]);
        printf("\n");
    }
}

/* AÑADIDO: grafo dirigido de prueba 0->1, 0->2, 1->2, 1->3, 2->3, 3->4, 4->0 */
int main(void)
{
    int A[n][n] = {{0, 1, 1, 0, 0},
                   {0, 0, 1, 1, 0},
                   {0, 0, 0, 1, 0},
                   {0, 0, 0, 0, 1},
                   {1, 0, 0, 0, 0}};
    int Ak[n][n];
    int k;
    printf("Longitud k: ");
    if (scanf("%d", &k) != 1 || k < 1)
        k = 2;
    ProductoK_esimo(A, k, Ak);
    printf("Caminos de longitud %d:\n", k);
    Escribe(Ak);
    return 0;
}
