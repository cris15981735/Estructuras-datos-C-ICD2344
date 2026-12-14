/*
 * Problema 17.17 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 417-418
 *
 * Enunciado:
 *   Codificar el algoritmo de Floyd.
 *
 * Análisis (libro): Si la matriz de pesos viene dada por A, se calcula la
 *   distancia mas corta entre todos los pares de nodos i,j del grafo dando
 *   el resultado en la matriz D. Además devuelve el camino codificado en la
 *   matriz P de tal manera que P[i,j]=0 si el camino más corto para ir de i
 *   a j es directo P[i,j] = k si k es el índice que permite calcular el
 *   valor más pequeño de D[i,j] y para ir del vértice i al vértice j, hay
 *   que ir primero del vértice i al k para posteriormente ir del vértice k
 *   al j. Se considera que 1.000 es la distancia infinito, y que el grafo
 *   tiene 5 vértices.
 *
 * CORRECCIÓN: "D[I][j]" -> "D[i][j]"; "D[i][,k] + D[k][,j]" -> "D[i][k] +
 *   D[k][j]"; falta ";" tras "P[i][j] = k".
 *
 * OBSERVACIÓN: P[i][j] = 0 significa "camino directo", pero 0 también es un
 *   vértice válido como intermedio (los vértices van de 0 a n-1), así que P
 *   no distingue ambos casos para el vértice 0. Se conserva.
 *
 * AÑADIDO: #include <stdio.h> y main de prueba con el grafo del problema
 *   17.3 (vértices 1 a 4 numerados aquí 0 a 3; el vértice 4 queda aislado).
 *
 * Prueba (AÑADIDO): la matriz D final es 7 5 8 7 / 6 6 3 2 / 9 3 6 5 / 4 4
 *   1 6 (vértices 0 a 3), igual al cálculo hecho a mano del 17.3; ver en
 *   problema_17_03_resuelto.c las dos diferencias con la tabla del libro.
 */
#include <stdio.h>   /* AÑADIDO */

#define Infinito 1000   /* distancia "infinita" */
#define n 5
#define Max -100        /* en A, valor que indica "no hay arco" */

void Floyd (float A[n][n], float D[n][n], int P[n][n])
{
   int i, j, k;
   for (i = 0; i < n; i++)
    for (j = 0; j < n; j++)
    {
       if (A[i][j] != Max)
         D[i][j] = A[i][j];
       else
             D[i][j] = Infinito;   /* CORRECCIÓN: D[I][j] */
       P[i][j] = 0;
    }
   for (k = 0; k < n; k++)
      for (i = 0;i < n; i++)
        for (j = 0; j < n; j++)
          if (D[i][j] > D[i][k] + D[k][j])

                {
                      D[i][j] = D[i][k] + D[k][j];   /* CORRECCIÓN: D[i][,k] + D[k][,j] */
                      P[i][j] = k;   /* CORRECCIÓN: faltaba ; */
                }
  }

/* AÑADIDO: main de prueba con el grafo del 17.3 */
int main(void)
{
    float A[n][n], D[n][n];   /* pesos y distancias mínimas */
    int P[n][n];              /* vértice intermedio */
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            A[i][j] = Max;
    A[0][0] = 7; A[0][1] = 5; A[1][0] = 7; A[1][3] = 2;
    A[2][1] = 3; A[3][0] = 4; A[3][2] = 1;
    Floyd(A, D, P);
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
            printf("%5.0f", D[i][j]);
        printf("\n");
    }
    return 0;
}
