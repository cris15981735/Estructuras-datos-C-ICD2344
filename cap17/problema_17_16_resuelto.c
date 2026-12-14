/*
 * Problema 17.16 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 416-417
 *
 * Enunciado:
 *   Escribir los tipos de datos y una función para codificar el algoritmo de
 *   Dijkstra.
 *
 * Análisis (libro): Se usa el valor de Infinito = 1000 para indicar que
 *   entre los vértices i, y j no existe arco. El grafo viene dado por la
 *   matriz de pesos M. Se da la distancia mínina del vértice 0 al resto de
 *   los vértices en el vector D[j] de tal forma que D[j], es la distancia
 *   del camino más corto para ir del vértice 0 al vértice j. El predecesor
 *   inmediato para la decodificiación del camino mínimo se dará en el
 *   vector P[j]. Se usan las funciones PertenceConjunto que decide si un
 *   vértice i está en un conjunto C. VacíaConj que crea el conjunto vacío,
 *   y AnadeConj que añade a un conjunto C un vértice, y el tipo de datos
 *   Conjunto .
 *
 * CORRECCIÓN: en Minimo "i+" -> "i++"; a la condición del if le falta un
 *   paréntesis de cierre; y llama a PertenceConj (errata) en vez de
 *   PerteneceConj, que es el nombre usado en Dijkstra.
 *
 * OBSERVACIÓN: Dijkstra no pone D[0] = 0; D[0] queda con M[0][0] (Infinito
 *   si no hay lazo en el vértice 0, como en la prueba). Se conserva.
 *
 * AÑADIDO: #include <stdio.h>, el tipo Conjunto con sus funciones (en el
 *   orden de parámetros que usa el código: conjunto primero) y main de
 *   prueba.
 *
 * Prueba (AÑADIDO): el grafo del problema 17.2 sin el vértice 6 (vértices 1
 *   a 5 numerados aquí 0 a 4) da D = 2 3 4 5 para los vértices 1 a 4 y P =
 *   0 1 2 2, que coincide con el 17.2 (restando 1 a cada vértice).
 */
#include <stdio.h>   /* AÑADIDO */

/* DEPENDENCIA AÑADIDA: el libro usa el tipo Conjunto y sus funciones sin
   escribirlos; se implementan con un array lógico de n elementos. */
#define Infinito 1000   /* peso que indica "no hay arco" */
#define n 5
typedef struct
{
    int e[n];   /* e[i] es 1 si el vértice i pertenece al conjunto */
} Conjunto;

void VaciaConj(Conjunto *C)
{
    int i;
    for (i = 0; i < n; i++)
        C->e[i] = 0;
}
void AnadeConj(Conjunto *C, int v) { C->e[v] = 1; }
int PerteneceConj(Conjunto C, int v) { return C.e[v]; }
/* FIN DEPENDENCIA */

int Minimo(float D[n], Conjunto C)
{
   int i, aux1;
   float aux;
   aux = Infinito;
   aux1 = 0;
   for (i = 1; i < n; i++)   /* CORRECCIÓN: i+ */
    if ((aux > D[i]) && (!(PerteneceConj(C,i))))   /* CORRECCIÓN */
    {
      aux = D[i];
      aux1= i;
    }
  return(aux1);
}

void Dijkstra(float M[n][n],float D[n], int P[n])
{
   int i, j, k;
   Conjunto C;

   VaciaConj(&C);
   AnadeConj(&C,0);
   for (i = 0; i < n; i++)
   {
     D[i] = M[0][i];
     P[i] = 0;
   }
   for(i = 0; i < n - 1; i++)
   {
     j = Minimo(D, C);
     AnadeConj(&C,j);
     for (k = 1; k < n; k++)
       if (! PerteneceConj(C,k))
        if (D[k] > D[j] + M[j][k])
        {
          D[k] = D[j] + M[j][k];
          P[k] = j;
        }
   }
}

/* AÑADIDO: main de prueba con el grafo del 17.2 sin el vértice 6 */
int main(void)
{
    float M[n][n];   /* matriz de pesos */
    float D[n];      /* distancias mínimas desde 0 */
    int P[n];        /* predecesores */
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            M[i][j] = Infinito;
    M[0][1] = 2; M[0][2] = 4; M[1][2] = 1; M[1][3] = 5;
    M[2][3] = 1; M[2][4] = 2; M[3][4] = 1;
    Dijkstra(M, D, P);
    for (i = 0; i < n; i++)
        printf("D[%d] = %.0f  P[%d] = %d\n", i, D[i], i, P[i]);
    return 0;
}
