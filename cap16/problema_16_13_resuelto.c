/*
 * Problema 16.13 (resuelto) - Capítulo 16, "Problemas resueltos avanzados"
 * Páginas 393-394
 *
 * Enunciado:
 *   Se denominan caminos Hamiltonianos a aquellos caminos que contienen
 *   exactamente una vez a todos y cada uno de los vértices del grafo. Se
 *   trata de escribir un programa que lea un grafo e imprimir todos sus
 *   caminos hamiltonianos, si los hay.
 *
 * Análisis (libro): Cada grafo se da en forma de lista de sus arcos, y cada
 *   arco viene indicado por una pareja de valores (nodo inicial, nodo
 *   final). Los nodos se designan por números enteros de rango 0..n. El
 *   final de datos del grafo se determina mediante la pareja (-1,-1). El
 *   programa hamiltoniano funciona a base a un subprograma recursivo
 *   Ensayar que, a partir del camino recorrido hasta ese momento: a)
 *   Determina si es Hamiltoniano, y lo escribe. b) Intenta prolongarlo,
 *   añadiendo un vértice, de todas las maneras posibles, y con cada una de
 *   ellas se llama recursivamente a sí mismo para completarlo si es
 *   posible. Se utiliza el tipo abstracto de datos Conjunto como estructura
 *   auxiliar en la que se almacenan los nodos del grafo. Las operaciones de
 *   entrada del grafo: LeeArco() y LeerDatos() se dejan como ejercicio. Se
 *   usan las variables globales A[n][n], como matriz de adyacencia,
 *   Camino[n] que almacena el camino en construcción y Encontrado que
 *   decide si existe algún camino Hamiltoniano.
 *
 * CAMBIO: void main (void) -> int main(void) con return 0.
 *
 * OBSERVACIÓN: el análisis dice que los nodos van de 0 a n, pero con los
 *   arrays de tamaño n deben ir de 0 a n-1. Se conserva el texto; LeeArco
 *   rechaza vértices fuera de 0..n-1.
 *
 * AÑADIDO: #include <stdio.h>, el TAD Conjunto y las funciones LeeArco y
 *   LeerDatos, que el libro "deja como ejercicio". LeerDatos lee pares "i
 *   j" hasta -1 -1, marca A[i][j] y añade i y j al conjunto de nodos.
 *
 * Prueba (AÑADIDO): con los arcos 0 1, 1 2, 2 0, 1 3 escribe el único
 *   camino hamiltoniano, 2 0 1 3; con 0 1, 2 1 escribe "no hay caminos
 *   hamiltonianos".
 */
#include <stdio.h>   /* AÑADIDO */

#define False 0
#define True 1
#define n 10
int A[n][n];     /* matriz de adyacencia */
int Camino[n];   /* camino en construcción */
int Encontrado;  /* True si hay algún camino hamiltoniano */

/* AÑADIDO: Conjunto con array lógico (el libro usa el TAD sin escribirlo) */
typedef struct
{
    int e[n];   /* e[i] es True si i pertenece al conjunto */
} Conjunto;

void VaciaConj(Conjunto *C)
{
    int i;
    for (i = 0; i < n; i++)
        C->e[i] = False;
}
int EsVacioConj(Conjunto C)
{
    int i;
    for (i = 0; i < n; i++)
        if (C.e[i])
            return False;
    return True;
}
void AnadeConj(int v, Conjunto *C) { C->e[v] = True; }
void BorraConj(int v, Conjunto *C) { C->e[v] = False; }
int PerteneceConj(int v, Conjunto C) { return v >= 0 && v < n && C.e[v]; }

int LeeArco (int *i, int* j);
void LeerDatos(Conjunto *Nodos);

void Ensayar(Conjunto Nodos, int k)
{
   int i, Ult;
   if (EsVacioConj(Nodos))                           /* antes de empezar como terminar*/
   {
     printf("Un camino hamiltoniano de este grafo es:\n");
     for (i = 0; i <= k; i++)
       printf("%3d", Camino[i]);

        printf("\n"); Encontrado = True;
     }
     else
     {
           /*prolongación del camino si se puede*/
        Ult = Camino[k];
         k ++;
        for (i = 0; i < n; i++)                                             /* para cada posibilidad*/
         if (PerteneceConj(i, Nodos ) && A[Ult][i])
          { /* es aceptable */
            Camino[k] = i;
            BorraConj(i,&Nodos);
            Ensayar(Nodos, k);
            AnadeConj(i,&Nodos);
          }
       }
 }

 int main(void)   /* CAMBIO: void main (void) */
 {
    int j;
    Conjunto Nodos;
    LeerDatos(&Nodos);
    Encontrado = False;
    for (j = 0; j < n; j++)
     if (PerteneceConj(j,Nodos))
     {
        Camino[0] = j;
       BorraConj(j,&Nodos);
       Ensayar(Nodos, 0);
       AnadeConj(j,&Nodos);
     }
    if (! Encontrado)   /* CAMBIO: sangría */
       printf(" no hay caminos hamiltonianos \n");
    return 0;   /* CAMBIO */
 }

/* AÑADIDO: lee un arco "i j"; devuelve 0 con -1 -1, fin de entrada o
   vértices fuera de 0..n-1 */
int LeeArco(int *i, int *j)
{
    if (scanf("%d %d", i, j) != 2 || *i == -1 || *j == -1)
        return False;
    return *i >= 0 && *i < n && *j >= 0 && *j < n;
}

/* AÑADIDO: lee los arcos y deja en Nodos los vértices que aparecen */
void LeerDatos(Conjunto *Nodos)
{
    int i, j;   /* arco i->j */
    VaciaConj(Nodos);
    printf("Arcos (i j), -1 -1 para terminar:\n");
    while (LeeArco(&i, &j))
    {
        A[i][j] = True;
        AnadeConj(i, Nodos);
        AnadeConj(j, Nodos);
    }
}
