/*
 * Problema 17.26 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 430-431
 *
 * Enunciado:
 *   Sea G un grafo dirigido y j un vértice del grafo. Se define la
 *   excentricidad del vértice j respecto del grafo G como el máximo de las
 *   longitudes de los caminos mínimos que van desde cualquier otro vértice i
 *   del grafo al vértice j. Se define el Centro del grafo G como el vértice
 *   que tiene mínima excentricidad. Supongamos que se tiene implememntado un
 *   grafo G a través de la matriz de pesos. Escribir un segmento de programa
 *   que: • Calcule la excentricidad de cada uno de los vértices del grafo y
 *   nos la presente en pantalla. • Calcule el centro del grafo y nos
 *   presente en pantalla la distancia mínima de cada uno de los vértices del
 *   grafo al centro.
 *
 * Análisis (libro): Para resolver el problema planteado basta con aplicar
 *   el algoritmo de Floyd. De esta forma se calcula la distancia mínima
 *   entre todos los vértices del grafo. Para calcular la excentricidad
 *   basta con encontrar el máximo de cada columna. El centro del grafo es
 *   el vértice que le corresponda el mínimo de las excentricidades. La
 *   solución que se plantea, parte de que se tiene calculada la matriz de
 *   distancias mímimas Q en una variable global. Las excentricidades de
 *   cada vértice se almacenan en la variable global Ex.
 *
 * CORRECCIÓN: en Excentricidad se compara con Q[i][j] pero se guarda
 *   A[i][j] (otra matriz, la de pesos); debe ser Maximo = Q[i][j].
 *
 * OBSERVACIÓN: el enunciado define la excentricidad con los caminos desde
 *   "cualquier otro vértice i", pero el código también toma Q[j][j]; con
 *   Q[j][j] = 0 no influye. CentrodelGrafo escribe el centro pero no "la
 *   distancia mínima de cada uno de los vértices del grafo al centro" que
 *   pide el enunciado. Se conserva.
 *
 * AÑADIDO: el libro da solo el "segmento de programa"; se añaden las
 *   declaraciones globales (n, A, Q, Ex), un Floyd sencillo para calcular Q
 *   (con Q[i][i] = 0) y main de prueba con el grafo del problema 17.3 sin
 *   el lazo del vértice 1 (vértices numerados 0 a 3).
 *
 * Prueba (AÑADIDO): las excentricidades salen 9, 5, 8 y 7, y el centro es
 *   el vértice 1.
 */
#include <stdio.h>

/* AÑADIDO: declaraciones que el segmento de programa del libro supone */
#define n 4                 /* número de vértices */
#define Infinito 1000       /* "no hay arco" */
float A[n][n];              /* matriz de pesos */
float Q[n][n];              /* distancias mínimas (Floyd) */
float Ex[n];                /* excentricidad de cada vértice */

void Excentricidad()
{
   int i, j; float Maximo;
   printf(" excentricidad de los vértices\n");
   for (j = 0;j<n;j++)
   {
      Maximo = Q[0][j];
      for (i = 1; i < n;i++)
      if (Q[i][j] > Maximo)
      Maximo = Q[i][j];   /* CORRECCIÓN: A[i][j] */
      Ex[j] = Maximo;
      printf(" La excentricidad de %d es %f\n", j,                  Maximo);
   };
}

void CentrodelGrafo()
{
  int i, Centro;
  float    Minimo;
  Minimo = Ex[0];
  Centro = 0;
  for(i=1;i<n;i++)
    if (Ex[i] < Minimo)
     {
        Minimo = Ex[i];
        Centro = i;

        };
     printf(" El centro del grafo es %d\n", Centro);
 }

/* AÑADIDO: Floyd simple: Q = distancias mínimas con Q[i][i] = 0 */
void Floyd(void)
{
    int i, j, k;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            Q[i][j] = (i == j) ? 0 : A[i][j];
    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                if (Q[i][k] + Q[k][j] < Q[i][j])
                    Q[i][j] = Q[i][k] + Q[k][j];
}

/* AÑADIDO: main de prueba */
int main(void)
{
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            A[i][j] = Infinito;
    A[0][1] = 5; A[1][0] = 7; A[1][3] = 2;
    A[2][1] = 3; A[3][0] = 4; A[3][2] = 1;
    Floyd();
    Excentricidad();
    CentrodelGrafo();
    return 0;
}
