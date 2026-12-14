/*
 * Problema 16.1 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 374-375
 *
 * Enunciado:
 *   Implementación de las operaciones primitivas para el manejo de un grafo
 *   mediante matriz de adyacencia.
 *
 * Análisis (libro): Se implementa el TAD Grafo estableciendo su estructura
 *   un conjuto de vértices y un conjunto de arcos. La implementación de los
 *   conjunto de vértices y arcos se realiza con un array lógico (los
 *   valores son True o False) para los vértices y una matriz Boolean para
 *   los arcos. Se supone que los vértices toman valores comprendidos entre
 *   0 y n-1, siendo n una constante previamente definida. Todas las
 *   funciones se implementan comprobando que los vétices implicados están
 *   en el grafo. La función AnadeArco añade los vértices del arco
 *   previamente. La función BorraVértice, además de borar el vértice, borra
 *   todos los arcos del grafo que incidan en él.
 *
 * CORRECCIÓN: "#define <stdlib.h>" no compila; se pone #include.
 *
 * CORRECCIÓN: las estructuras se declaran como "struct Grafo" y "struct
 *   Arco" pero se usan como Grafo y Arco (estilo C++); se convierten en
 *   typedef.
 *
 * CORRECCIÓN: en PerteneceVertice el comentario "/ * Decide si un vértice
 *   está en el grafo" no se cierra y se come el código; se cierra.
 *
 * OBSERVACIÓN: el análisis dice que todas las funciones comprueban que los
 *   vértices están en el rango, pero AnadeArco y BorraArco no lo comprueban
 *   (con un vértice fuera de 0..n-1 escriben fuera de la matriz). Se
 *   conserva.
 *
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>   /* CORRECCIÓN: #define <stdlib.h> */
#define n 10
#define True 1
#define False 0
typedef struct Grafo   /* CORRECCIÓN: typedef */
{
   int V[n], A[n][n];   /* V[i]: si el vértice i está; A[i][j]: si está el arco i->j */
} Grafo;
typedef struct Arco    /* CORRECCIÓN: typedef */
{
    int u,v;            /* origen y destino del arco */
} Arco;

void Inicializa (Grafo *G)
{ /* no tiene ni vértices ni arcos */
    int i,j;
    for(i = 0; i < n; i++)
    {
       G->V[i] = False;
       for(j = 0; j < n; j++)
         G->A[i][j] = False;
    }
}

void AnadeVertice(Grafo *G, int v)
{
   /*Añade el vértice v al grafo */
   if ((0 <= v) && (v < n))
      G->V[v] = True;
}
void AnadeArco( Grafo *G, Arco Arc)
{
    /* Añade un arco al grafo, para lo cual debe añadir por si no están primeramente los dos
    vértices del arco*/
    AnadeVertice(G, Arc.u);
    AnadeVertice(G,Arc.v);

    G->A[Arc.u][Arc.v] = True;
}

void BorraArco(Grafo *G, Arco Arc)
{
    /* elimina el arco del grafo */
    G->A[Arc.u][Arc.v] = False;
}

void BorraVertice( Grafo *G, int v)
{
    /* elimina el vértice v y todos los arcos que lo tengan de origen o destino*/
    int i;
  if((0 <= v) && (v < n))
  {
        G->V[v] = False;
       for ( i = 0; i < n; i++)
        {
           G->A[i][v] = False;
           G->A[v][i] = False;
      }
  }
}

int PerteneceVertice( Grafo G, int v)
{
   /* Decide si un vértice está en el grafo */   /* CORRECCIÓN: comentario sin cerrar */
   if(( 0 <= v) && (v < n))
     return (G.V[v]) ;
   else
    return(False);
}

int PerteneceArco( Grafo G, Arco Arc)
{
   /* decide si un arco está en el grafo */
   int sw;
   sw = PerteneceVertice(G,Arc.u) && PerteneceVertice(G,Arc.v);
   if(sw)
     return (G.A[Arc.u][Arc.v]);
     else
     return(False);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Grafo G;                       /* grafo de prueba */
    Arco a1 = {1, 2}, a2 = {2, 3}; /* arcos de prueba */

    Inicializa(&G);
    AnadeArco(&G, a1);
    AnadeArco(&G, a2);
    printf("Vértice 2: %d, arco 1->2: %d, arco 2->1: %d\n",
           PerteneceVertice(G, 2), PerteneceArco(G, a1), PerteneceArco(G, (Arco){2, 1}));
    BorraVertice(&G, 2);
    printf("Tras borrar el vértice 2: vértice 2: %d, arco 1->2: %d, vértice 3: %d\n",
           PerteneceVertice(G, 2), PerteneceArco(G, a1), PerteneceVertice(G, 3));
    BorraArco(&G, a2);
    return 0;
}
