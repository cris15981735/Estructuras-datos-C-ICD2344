/*
 * Problema 16.4 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 381-382
 *
 * Enunciado:
 *   Codificar una función recursiva que realice el recorrido en profundidad
 *   del grafo G a partir del vértice v.
 *
 * Análisis (libro): El recorrido en profundidad se implementa utilizando la
 *   técnica recursiva, ya que la propia definición se adapta íntegramente a
 *   la definición recursiva del recorrido. En este caso la lista de
 *   vértices visitados y la cola C son variables globales y se inicializa
 *   "fuera" de la función RecorridoEnProfundidadRec. Se usan las
 *   declaraciones y algunas funciones del Ejercicio 16.2.
 *
 * CAMBIO: las variables globales Visitados y C se escriben una por línea
 *   con su explicación.
 *
 * AÑADIDO: DEPENDENCIA con las declaraciones y funciones de 16.2 y con las
 *   primitivas de colas, y main de prueba que inicializa Visitados y C
 *   "fuera" de la función, como indica el análisis.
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
/* FIN DEPENDENCIA */

ListaG *Visitados;   /* vértices ya visitados (global) */
Cola *C;             /* cola con el orden del recorrido (global) */

void RecorridoEnProfundidadRec(ListaG *G,int v)
{
    ItemG dato;
    ListaAdy *Ady;
    ListaG *Ant,*Pos;
    AnadeC(C,v);

      dato.v = v;
      AnadeVertice(&Visitados,dato);
      EncuentraPosGrafo(G,dato,&Ant,&Pos);
      if(Pos != NULL)
      {
        Ady = Pos->el.Ady;
        while (Ady != NULL)
        {
          dato.v = Ady->el.v;
          if(!PerteneceVertice(Visitados,dato))
             RecorridoEnProfundidadRec(G,dato.v);
          Ady = Ady->sig;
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
    Cola Recorrido;        /* cola a la que apunta C */
    C = &Recorrido;
    VaciaC(C);
    Inicializa(&Visitados);
    RecorridoEnProfundidadRec(G, 1);
    printf("Profundidad (recursivo) desde 1: ");
    EscribeCola(C);
    return 0;
}
