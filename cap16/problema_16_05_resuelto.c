/*
 * Problema 16.5 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 382-383
 *
 * Enunciado:
 *   Codificar una función iterativa que realice el recorrido en profundidad
 *   del grafo G a partir del vértice v.
 *
 * Análisis (libro): La función RecorrdidoEnProfundidad usa las primitivas
 *   de gestión de colas, pilas y las declaraciones y algunas funciones
 *   definidas en el Ejercicio 16.2. La codificación es parecida a la del
 *   recorrido en anchura, excepto que para simular la recursividad del
 *   recorrido en profundidad se usa una pila P(implementada con una lista
 *   enlazada).Se introducen los vértices en la lista de visitados así como
 *   a la cola C después de salir de la pila P. Para que el recorrido en
 *   profundidad del Ejercicio 16.4 y el que se codifica en este ejercicio
 *   sean el mismo se usa una pila auxiliar P1 cuyo único objetivo es que
 *   los vértices de la lista de Adyacencia Ady aparezcan en la pila P en el
 *   mismo orden en el que son tratados en el recorrido en profunidad
 *   recursivo.
 *
 * CORRECCIÓN: en el libro VaciaP(&P1) está dentro del bucle que recorre la
 *   lista de adyacencia, así que P1 se vacía en cada vuelta y solo se apila
 *   el último adyacente: el recorrido se salta vértices (con el grafo de
 *   prueba daba 1 2 4). Se pone antes del bucle.
 *
 * CORRECCIÓN: un vértice puede estar apilado dos veces (se apila al verlo,
 *   antes de visitarlo); el libro lo vuelve a añadir a la cola al sacarlo
 *   por segunda vez (por ejemplo con 0->2, 0->1, 2->1 daba 0 2 1 1). Se
 *   añade "si ya está visitado, continuar" tras BorrarP. Con estas dos
 *   correcciones el resultado coincide con el recorrido recursivo del 16.4
 *   en 2.000 grafos aleatorios.
 *
 * AÑADIDO: DEPENDENCIA con las declaraciones y funciones de 16.2 y con las
 *   primitivas de colas y pilas, y main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones y funciones del problema 16.2 que se usan aquí.
   En 16.2 la función se llama PertenceVertice (errata); aquí se usa
   PerteneceVertice, que es el nombre que emplea el libro en este problema. */
#define False 0
#define True 1
/* CORRECCIÓN: el libro usa los nombres de las estructuras sin "struct"
   (estilo C++); se declaran los typedef antes de las estructuras. */
typedef struct Arco Arco;         /* arco u->v con su valor */
typedef struct ItemAdy ItemAdy;   /* vértice destino y valor del arco */
typedef struct ListaAdy ListaAdy; /* nodo de una lista de adyacencia */
typedef struct ItemG ItemG;       /* vértice y su lista de adyacencia */
typedef struct ListaG ListaG;     /* nodo de la lista general de vértices */
struct Arco
{
   int u,v;
   float valor;
};
struct ItemAdy
{
   int v;
   float valor;
};
struct ListaAdy
{
   ItemAdy el;
   struct ListaAdy* sig;
};
struct ItemG
{
   int v;
   ListaAdy *Ady;
  } ;
struct ListaG
{
   ItemG el ;
   ListaG *sig;
};

void Inicializa(ListaG **Primero)
{
   (*Primero)=NULL;
}

int PerteneceConjuntoAdy (ListaAdy* Primero, ItemAdy dato)
{
 ListaAdy *ptr;
 for (ptr = Primero; ptr != NULL; ptr = ptr ->sig )
 if (ptr-> el.v == dato.v)
   return True;
 return False;
}

void AnadeConjuntoAdy(ListaAdy** Primero, ItemAdy dato)
{
 /* añade vértice a la lista de adyacencia */
 ListaAdy *nuevo ;
 if(!PerteneceConjuntoAdy(*Primero,dato))
 {
    nuevo = (ListaAdy*)malloc(sizeof(ListaAdy));
    nuevo -> el = dato;
     nuevo -> sig = *Primero;
    *Primero= nuevo;
   }
}

int PerteneceVertice(ListaG* Primero, ItemG dato)
{
 ListaG *ptr;
 for (ptr = Primero; ptr != NULL; ptr = ptr ->sig )
   if (ptr-> el.v == dato.v)
     return True;
 return False;
}

void AnadeVertice(ListaG** Primero, ItemG dato)
{
  ListaG *nuevo ;
  if(!PerteneceVertice(*Primero,dato))
  {
     nuevo = (ListaG*)malloc(sizeof(ListaG));
     nuevo -> el = dato;
      nuevo -> sig = *Primero;
     *Primero= nuevo;
  }
}

void EncuentraPosGrafo(ListaG *Primero, ItemG dato,ListaG **Ant, ListaG **Pos)
/* en Ant y Pos retorna la direccióndel nodo anterior y la posición donde se encuentra. Si no se
    encontrara, retorna en Pos el valor de NULL */
{
   ListaG* ptr, *ant;
   int enc = False;
   ptr = Primero;
   ant = NULL;
   while (( ! enc) && (ptr != NULL))
   {
       enc = (ptr->el.v == dato.v);
        if (!enc)
        {
          ant = ptr;
          ptr = ptr -> sig;
        }
   }
  *Ant = ant;
  *Pos = ptr;
}

void AnadeArco(ListaG **Primero,Arco arc)
{
  ItemG dato;
  ItemAdy dato1;
  ListaG *Ant,*Pos;
  dato.v = arc.u;
  dato.Ady = NULL;
  AnadeVertice( Primero, dato);
  dato.v=arc.v;
  AnadeVertice( Primero, dato);
  dato.v = arc.u;
  EncuentraPosGrafo(*Primero, dato,&Ant,&Pos);
  dato1.v = arc.v;
  dato1.valor = arc.valor;
  AnadeConjuntoAdy(&(Pos->el.Ady), dato1);
}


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
/* FIN DEPENDENCIA */

void RecorridoEnProfundidad(ListaG *G,int v, Cola *C)
{
    Pila *P,*P1;
    ItemG dato;
    ListaAdy *Ady;
    ListaG *Visitados, *Ant, *Pos;
    VaciaC(C);
    VaciaP(&P);
    AnadeP(&P,v);
    Inicializa(&Visitados);
    while (!EsVaciaP(P))
    {
      dato.v = PrimeroP(P);
      BorrarP(&P);
    if (PerteneceVertice(Visitados, dato))   /* CORRECCIÓN: ya visitado */
        continue;
      AnadeC(C,dato.v);
      AnadeVertice(&Visitados,dato);
      EncuentraPosGrafo(G,dato,&Ant,&Pos);
      if(Pos != NULL)
      {
        Ady = Pos->el.Ady;
        VaciaP(&P1);   /* CORRECCIÓN: en el libro está dentro del while siguiente */
        while (Ady != NULL)
        {
              dato.v = Ady->el.v;
              if(!PerteneceVertice(Visitados,dato))
                AnadeP(&P1,dato.v);
              Ady = Ady->sig;
             }
           while(!EsVaciaP(P1))
           {
             dato.v = PrimeroP(P1);
             BorrarP(&P1);
             AnadeP(&P,dato.v);
           }
       }
   }
}

/* AÑADIDO: grafo de prueba. AnadeConjuntoAdy inserta al principio, así que
   cada lista de adyacencia queda en orden inverso al de inserción:
   1: 3 2    2: 5 4    3: 4    4: 1    5: 3 */
ListaG *Grafo(void)
{
    ListaG *G;   /* grafo que se construye */
    Arco a[] = {{1, 2, 0}, {1, 3, 0}, {2, 4, 0}, {3, 4, 0}, {4, 1, 0}, {2, 5, 0}, {5, 3, 0}};
    int i;
    Inicializa(&G);
    for (i = 0; i < 7; i++)
        AnadeArco(&G, a[i]);
    return G;
}

/* AÑADIDO: escribe y vacía la cola con el recorrido */
void EscribeCola(Cola *C)
{
    while (!EsVaciaC(*C))
    {
        printf("%d ", PrimeroC(*C));
        BorrarC(C);
    }
    printf("\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    ListaG *G = Grafo();   /* grafo de prueba */
    Cola C;                /* vértices en el orden del recorrido */
    RecorridoEnProfundidad(G, 1, &C);
    printf("Profundidad (iterativo) desde 1: ");
    EscribeCola(&C);
    return 0;
}
