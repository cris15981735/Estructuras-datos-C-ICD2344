/*
 * Problema 17.19 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 418-420
 *
 * Enunciado:
 *   Codificar algoritmo de Prim.
 *
 * Análisis (libro): Se usa el valor de Infinito = 1000 para indicar que
 *   entre los vértices i, y j no existe arco. El grafo viene dado por la
 *   matriz de pesos M de tal manera que si entre los vértices i y j no
 *   existe arista entonces M[i,j]=M[j,i]= infinito. El árbol de expansión
 *   se dará en una matriz A, con las mismas características que la matriz
 *   M. Se parte del vértice 0, y de un conjunto C de tal manera que cuando
 *   un vértice esté en C ya se encuentra en el árbol de expansión en
 *   construcción. Un vector de distancias D mantiene la distancia mínima de
 *   los vértices que no estén en C al árbol de expansión en construcción.
 *   Se implementa una función Mínimo que encontrará el índice j de
 *   D(vértice del grafo) que hace que D[j] sea mínimo de entre todos los
 *   vértices que no estén en el conjunto C.El predecesor inmediato para la
 *   decodificiación del camino mínimo se dará en el vector P[j]. Se usan
 *   las funciones PertenceConjunto que decide si un vértice i está en un
 *   conjunto C. VacíaConj que crea el conjunto Vacío, y AnadeConj que añade
 *   a un conjunto C un vértice. El tipo Conjunto se supone ya declarado.
 *
 * CORRECCIÓN: en Minimo la condición del if tiene un paréntesis de menos y
 *   llama a PertenceConj (errata) en vez de PerteneceConj.
 *
 * CORRECCIÓN: "A[P[j],j]=D[j]; A[j,P[j]]=D[j];" usa la sintaxis de Pascal
 *   (en C la coma es el operador coma y no compila); se pone A[P[j]][j] y
 *   A[j][P[j]].
 *
 * CORRECCIÓN: al actualizar las distancias el libro compara con A[j][k] (el
 *   árbol, que vale Infinito salvo en las aristas ya elegidas), así que D
 *   casi nunca se actualiza y el árbol sale mal. Debe usarse la matriz de
 *   pesos: M[j][k].
 *
 * AÑADIDO: #include <stdio.h>, el tipo Conjunto (que el libro supone
 *   declarado) y main de prueba con el grafo del problema 17.5 (vértices 1
 *   a 5 numerados aquí 0 a 4).
 *
 * Prueba (AÑADIDO): da las aristas 0-1 (1), 0-4 (2), 2-4 (2) y 3-4 (4),
 *   coste 9. El 17.5 elige 2-5 en lugar de 1-5 (aquí 1-4 en lugar de 0-4);
 *   las dos pesan 2, así que ambos árboles son mínimos.
 */
#include <stdio.h>   /* AÑADIDO */

/* DEPENDENCIA AÑADIDA: el tipo Conjunto "se supone ya declarado"; se
   implementa con un array lógico de n elementos. */
#define Infinito 1000   /* peso que indica "no hay arista" */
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
   /*Encuentra el índice de D (vértice del grafo) que hace que D[j] sea mínimo
   entre todos los vértices que no estén en el conjunto C*/
   int i, aux1;
   float aux;
   aux = Infinito;
   aux1 = 0;
   for ( i = 1; i < n; i++)
     if ((aux > D[i]) && (!(PerteneceConj(C,i))))   /* CORRECCIÓN */
     {
       aux = D[i];
       aux1 = i;
     }
   return(aux1);
}

void Prim(float M[n][n],float A[n][n])
{
      /*M es la matriz de pesos del grafo G. En A se da el árbol de expansión*/
       int i, j, k, P[n];
       float D[n];
       Conjunto C;
       VaciaConj(&C);
       AnadeConj(&C,0);
    for (i = 0; i < n; i++)
    {
        D[i] = M[0][i];
        P[i] = 0;
        for(j = 0; j < n; j++)
            A[i][j] = Infinito;
    }
    for(i=0;i<n-1;i++)
    {
       j = Minimo(D, C);
       AnadeConj(&C,j);
       A[P[j]][j]=D[j];   /* CORRECCIÓN: A[P[j],j] */
       A[j][P[j]]=D[j];   /* CORRECCIÓN: A[j,P[j]] */
       for (k = 1; k < n; k++)
         if (! PerteneceConj(C,k))
            if (D[k] > M[j][k] )   /* CORRECCIÓN: A[j][k] */
          {
             D[k] = M[j][k];   /* CORRECCIÓN: A[j][k] */
             P[k] = j;
          }
  }
}

/* AÑADIDO: main de prueba con el grafo del 17.5 */
int main(void)
{
    float M[n][n], A[n][n];   /* pesos y árbol de expansión */
    int i, j;
    float coste = 0;          /* suma de las aristas del árbol */
    int a[][3] = {{0,1,1}, {0,4,2}, {0,2,4}, {0,3,6}, {1,4,2},
                  {1,2,3}, {4,2,2}, {4,3,4}, {3,2,5}};   /* aristas u v peso */
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            M[i][j] = Infinito;
    for (i = 0; i < 9; i++)
        M[a[i][0]][a[i][1]] = M[a[i][1]][a[i][0]] = a[i][2];
    Prim(M, A);
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (A[i][j] != Infinito)
            {
                printf("%d-%d (%.0f)\n", i, j, A[i][j]);
                coste += A[i][j];
            }
    printf("Coste: %.0f\n", coste);
    return 0;
}
