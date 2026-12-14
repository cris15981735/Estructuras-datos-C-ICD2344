/*
 * Problema 16.12 (resuelto) - Capítulo 16, "Problemas resueltos avanzados"
 * Páginas 389-393
 *
 * Enunciado:
 *   Durante el recorrido en profundidad de un grafo dirigido, cuando se
 *   recorren ciertos arcos, se llega a vértices aún sin visitar. Los arcos
 *   que llevan a vértices nuevos se conocen como arcos de árbol y forman un
 *   bosque abarcador en profundidad para el grafo dirigido dado. .Además de
 *   los arcos del árbol existen otros tipos de arcos diferentes que se
 *   llaman arcos de retroceso, arcos de avance y arcos cruzados:
 *   • Un arco se dice que es de retroceso si va de un nodo del árbol a otro
 *   que es su predecesor. • Un arco se dice que es de avance si va de un
 *   nodo del árbol a otro nodo del árbol ya construido pero que es un
 *   descendiente de él. • Un arco se dice que es cruzado si va de un nodo
 *   del árbol a otro que no está relacionado por la relación jerárquica
 *   definida en el árbol.
 *   Escribir un programa que lea un grafo y calcule el bosque abarcador, y
 *   los arcos de avance, retroceso y cruzado.
 *
 * Análisis (libro): Para distinguir entre cada uno de estos arcos basta con
 *   numerar los nodos del árbol según se va realizando el recorrido en
 *   profundidad. Si se codifica recursivamente entoces si numero[v]=cont
 *   basta con hacer cont++ cada vez que se realiza una llamada recursiva. A
 *   esto se llama numeración en profundidad. Los arcos de avance van de
 *   vértices de baja numeración a vértices de alta numeración, siempre que
 *   estén en el mismo árbol. Los arcos de retroceso van de los vértices de
 *   alta numeración a vértices de baja numeración siempre que estén dentro
 *   del mismo árbol. Los arcos cruzados relacionan vértices que no están
 *   relacionados por la relación de jerarquía definida por los árboles del
 *   bosque abarcador. Por lo tanto: • Un arco (i,j) es de retroceso, si i
 *   es sucesor de j en el bosque abarcador, y además numero[i] > número[j]
 *   y el arco (i,j) no está en el bosque abarcador. • Un arco (i,j) es de
 *   avance, si j es sucesor de i en el bosque abarcador, y además (i,j) no
 *   es arco del bosque abarcador. • Son arcos cruzados aquellos que son
 *   arcos del grafo y sus vértices no son ni antecesores ni descendientes
 *   entre sí en el bosque abarcador. Para construir el árbol abarcado a
 *   partir de un vértice v, basta con hacer un recorrido en profundidad
 *   almacenando el resultado en un cola C y numerando los vértices Numerop
 *   de acuerdo con el valor de cont , para posteriormente, ir sacando los
 *   vértices de la cola y creando los arcos del árbol en la matriz A1. Este
 *   trabajo lo realiza la función ArbolAbarcador. La función main, se
 *   encarga de construir el bosque abarcador llamando a la función
 *   anterior, iterativmente hasta que se marquen todos los vértices. Los
 *   vértices marcados se alamacenan en un Conjunto de Visitados cuyas
 *   funciones de tratamiento se suponen ya implementadas, así como todas
 *   las primitivas para manejar pilas y colas.
 *
 * CORRECCIÓN: ArbolAbarcador declara una variable local "Cola C;" que tapa
 *   a la cola global que llena RecorridoEnProfundidad; la local queda vacía
 *   y PrimeroC(C) falla. Se elimina la declaración local.
 *
 * CORRECCIÓN: en UesSucesordeV "for(i = 0; i < ; i++)" no compila; se pone
 *   "i < n".
 *
 * CAMBIO: void main (void) -> int main(void) con return 0; se quita la
 *   variable local "visitados" (en minúscula) que no se usa (el código usa
 *   la global Visitados); llaves en el if/else anidado de UesSucesordeV
 *   (mismo significado; evita el aviso de else ambiguo).
 *
 * AÑADIDO: variables globales, colas, pilas y Conjunto que el libro supone
 *   ya implementados, y las funciones LeeGrafo y EscribeMatriz que "se
 *   deja[n] como ejercicio". LeeGrafo lee arcos "i j peso" hasta leer -1.
 *
 * Prueba (AÑADIDO): con los arcos 0 1, 1 2, 2 0, 0 2, 3 1, 3 4, 4 3 (peso
 *   1) el bosque es 0->1->2 y 3->4; retroceso: 2->0 y 4->3; avance: 0->2;
 *   cruzado: 3->1. Los vértices 5 a 9 quedan como árboles de un solo
 *   vértice.
 */
#include <stdio.h>
#include <stdlib.h>
#define False 0
#define True 1
#define n 10
#define Max -100   /* valor que indica "no hay arco" */


/* DEPENDENCIA AÑADIDA: el libro usa las primitivas de colas "implementadas
   con un registro con dos punteros Frente y Final a una lista enlazada"
   (capítulo 11) sin escribirlas; se escriben con esos nombres. */
typedef struct NodoC
{
    int el;                  /* vértice guardado */
    struct NodoC *sig;       /* siguiente de la cola */
} NodoC;
typedef struct
{
    NodoC *Frente, *Final;   /* primer y último nodo */
} Cola;

void VaciaC(Cola *C) { C->Frente = C->Final = NULL; }
int EsVaciaC(Cola C) { return C.Frente == NULL; }
int PrimeroC(Cola C) { return C.Frente->el; }

void AnadeC(Cola *C, int el)
{
    NodoC *nuevo = (NodoC*)malloc(sizeof(NodoC));   /* nodo nuevo al final */
    nuevo->el = el;
    nuevo->sig = NULL;
    if (C->Frente == NULL)
        C->Frente = nuevo;
    else
        C->Final->sig = nuevo;
    C->Final = nuevo;
}

void BorrarC(Cola *C)
{
    NodoC *aux = C->Frente;   /* nodo que se libera */
    C->Frente = aux->sig;
    if (C->Frente == NULL)
        C->Final = NULL;
    free(aux);
}

/* DEPENDENCIA AÑADIDA: pila de enteros con lista enlazada (capítulo 10),
   con los nombres que usa el libro. */
typedef struct Pila
{
    int el;                  /* vértice guardado */
    struct Pila *sig;        /* elemento de debajo */
} Pila;

void VaciaP(Pila **P) { *P = NULL; }
int EsVaciaP(Pila *P) { return P == NULL; }
int PrimeroP(Pila *P) { return P->el; }

void AnadeP(Pila **P, int el)
{
    Pila *nuevo = (Pila*)malloc(sizeof(Pila));   /* nueva cima */
    nuevo->el = el;
    nuevo->sig = *P;
    *P = nuevo;
}

void BorrarP(Pila **P)
{
    Pila *aux = *P;   /* cima que se libera */
    *P = aux->sig;
    free(aux);
}

/* DEPENDENCIA AÑADIDA: Conjunto con array lógico de n elementos (el libro
   supone "ya implementadas" sus funciones). */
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
void AnadeConj(int v, Conjunto *C) { C->e[v] = True; }
int PerteneceConj(int v, Conjunto C) { return v >= 0 && v < n && C.e[v]; }
int DistintoConj(Conjunto A, Conjunto B)
{
    int i;
    for (i = 0; i < n; i++)
        if (A.e[i] != B.e[i])
            return True;
    return False;
}

/* AÑADIDO: variables globales que el código usa y el libro no declara */
float A[n][n];      /* matriz del grafo: A[i][j] = peso, o Max si no hay arco */
float A1[n][n];     /* matriz del bosque abarcador */
float A2[n][n];     /* matriz de arcos de retroceso, avance o cruzados */
Cola C;             /* vértices en orden del recorrido en profundidad */
Conjunto Visitados; /* vértices ya marcados */
int Cont;           /* contador de la numeración en profundidad */
int Numerop[n];     /* Numerop[v]: número en profundidad de v */
/* FIN DEPENDENCIA */


void LeeGrafo(float A[n][n]);        /* Lee el grafo, se deja como ejercicio */
void EscribeMatriz(float A[n][n]);    /* Lee el grafo, se deja como ejercicio */
void RecorridoEnProfundidad(int v)
{
  int j;
  /*Realiza un recorrido en profundidad del a partir del vertice v*/
  AnadeC(&C, v);
  AnadeConj(v,&Visitados);
  Cont ++;
  Numerop[v] = Cont;
  for (j = 0; j < n; j++)
   if (A[v][j] != Max)
    if (!PerteneceConj(j,Visitados))
        RecorridoEnProfundidad(j);
}

void ArbolAbarcador(int v, float A1[n][n])
{
  int e1, e,e2;
  /* CORRECCIÓN: aquí el libro declara "Cola C;" local; se usa la global */
  Pila *P;
  VaciaC(&C);
  Cont = 0;
  RecorridoEnProfundidad(v);
  e1 = PrimeroC(C);
  BorrarC(&C);
  VaciaP(&P);
  AnadeP(&P, e1);
  while (!EsVaciaC(C))
  {
      e = PrimeroC(C);
     if (A[e1][e] != Max)
     {
       AnadeP(&P, e);
       A1[e1][e] = A[e1][e];
       e1 = e;
     }

        else
        {
           do
           {
             BorrarP(&P);
             e2 = PrimeroP(P);
           }
         while ( A[e2][e] == Max);
            AnadeP(&P, e);
          A1[e2][e] = A[e2][e];
         e1 = e;
        };
       BorrarC(&C);
   }
}

int UesSucesordeV(int u,int v,float B[n][n])
{
 /*nos dice si u esta entre los sucesores de v, usando la matriz B*/
 int z[n],i, j, Exito;
 Pila *P;
 Exito = False;
 VaciaP(&P);
 for(i = 0; i < n; i++)   /* CORRECCIÓN: i < ; */
   z[i] = False;
 i = v;
 AnadeP(&P, i);
 z[i] = True;
 while ((! EsVaciaP(P)) && ( ! Exito))
 {
    i = PrimeroP(P);
    BorrarP(&P);
    for ( j = 0; j < n; j++)
       if ((B[i][j] != Max)&& (! z[j]))
       {                              /* CAMBIO: llaves */
         if (u == j)
         Exito = True;
          else
         {
            AnadeP(&P, j);
            z[j] = True;
         }
       }
 }
 return (Exito);
}

void ArcosDeRetroceso(float A[n][n],float A1[n][n],float A2[n][n])
{
   /*un arco (i,j) es de retroceso , si        i es sucesor de j    en   el   bosque   abarcador,   y
     además numero[i] > número[j]*/
   int i, j;
 for (i = 0; i < n; i++)
   for (j = 0; j < n; j++)
   {

        A2[i][j] = Max;
         if ((A[i][j] != Max) && (A1[i][j]==Max) && (Numerop[i] > Numerop[j])
                    && ( UesSucesordeV(i,j,A1)))
           A2[i][j] = A[i][j];
    }
}

void ArcosDeAvance( float A[n][n],float A1[n][n],float A2[n][n])
{
   /*un arco (i,j) es de avance , si j es sucesor de i en el bosque abarcador,
      y además (i,j) no es arco del bosque abarcador*/
   int i, j;
   for (i = 0; i < n; i++)
    for (j = 0; j < n; j++)
    {
       A2[i][j] = Max;
       if ((A[i][j] != Max)&&(A1[i][j] == Max) && ( UesSucesordeV(j,i,A1)))
           A2[i][j] = A[i][j];
    }
}

void ArcosCruzados(float A[n][n],float A1[n][n], float A2[n][n])
{
  /*Son arcos cruzados aquellos que son arcos del grafo y no son ni antecesores ni   descendientes
    entre sí en el bosque abarcador*/
    int i, j;
    for (i = 0; i < n; i++)
     for (j = 0; j < n; j++)
       {
          A2[i][j] = Max;
         if ((A[i][j] != Max) && (A1[i][j] == Max) && ( !UesSucesordeV(j,i,A1))
             && (!UesSucesordeV(i,j,A1)))
             A2[i][j] = A[i][j];
     }
  }

int main(void)   /* CAMBIO: void main (void) */
{
    int i, j;
    Conjunto Universo;   /* todos los vértices; CAMBIO: se quita "visitados" (no se usa) */
    LeeGrafo(A);
    printf(" matriz de distancias \n"); EscribeMatriz(A);
    for (i = 0; i < n; i++)
     for (j = 0; j < n; j++)
          A1[i][j] = Max;
    VaciaConj(&Visitados);
    VaciaConj(&Universo);
    for (i = 0; i < n; i++)
         AnadeConj(i,&Universo);
    while (DistintoConj(Visitados,Universo))
  {
        i= 0;
      while (PerteneceConj(i,Visitados))

           i++;
       ArbolAbarcador(i, A1);
    }
    printf(" matriz de bosque abarcador\n");
   EscribeMatriz(A1);
   ArcosDeRetroceso(A, A1, A2);
   printf(" matriz de arcos de retroceso \n");
   EscribeMatriz(A2);
   ArcosDeAvance(A, A1, A2);
   printf(" matriz de arcos de avance \n");
   EscribeMatriz(A2);
   ArcosCruzados(A, A1, A2);
   printf(" matriz de arcos cruzados \n");
   EscribeMatriz(A2);
   return 0;   /* CAMBIO */
}

/* AÑADIDO: lee arcos "i j peso" hasta leer -1 (o fin de entrada) */
void LeeGrafo(float A[n][n])
{
    int i, j;      /* origen y destino */
    float peso;    /* peso del arco */
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            A[i][j] = Max;
    printf("Arcos (i j peso), -1 para terminar:\n");
    while (scanf("%d", &i) == 1 && i != -1 && scanf("%d %f", &j, &peso) == 2)
        if (i >= 0 && i < n && j >= 0 && j < n)
            A[i][j] = peso;
}

/* AÑADIDO: escribe la matriz; "-" donde no hay arco */
void EscribeMatriz(float A[n][n])
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            if (A[i][j] == Max)
                printf("    -");
            else
                printf("%5.1f", A[i][j]);
        printf("\n");
    }
}
