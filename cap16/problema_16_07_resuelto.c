/*
 * Problema 16.7 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 385-386
 *
 * Enunciado:
 *   Escribir un módulo de programa que de un camino mínimo si existe para ir
 *   de v a v1 en un grafo no valorado. El camino mínimo de un grafo no
 *   valorado es cualquier camino cuyo número de arcos para ir de v a v1 sea
 *   mínimo.
 *
 * Análisis (libro): Para encontrar el camino mínimo para ir del vértice v
 *   al v1, basta con aplicar un recorrido en anchura desde el vértice v y
 *   parar cuando se visite v1. Si no se consigue visitar el vértice v1 no
 *   hay camino. Una codificación puede verse en el Ejercicio 16.3. El bucle
 *   while (!EsVaciaC(C1)) debe cambiarse de la siguiente forma: while
 *   (!EsVaciaC(C1)&&!Fin), tal y como expresa la codificación siguiente:
 *
 * El libro solo da un fragmento (transcrito abajo) que muestra el cambio
 *   del bucle principal del recorrido en anchura del problema 16.3. Ese
 *   fragmento no compila por sí solo ("fin" frente a "Fin", y omite sacar
 *   el vértice de la cola y recorrer su lista de adyacencia). Aquí se
 *   aplica el cambio a la función completa del 16.3, que pasa a llamarse
 *   CaminoMinimo.
 *
 * OBSERVACIÓN: la cola C del libro da los vértices visitados en anchura
 *   hasta llegar a v1, no el camino. AÑADIDO: el array Anterior guarda
 *   desde qué vértice se llegó a cada uno, para poder escribir el camino
 *   mínimo.
 *
 * AÑADIDO: DEPENDENCIA con las declaraciones y funciones de 16.2 y las
 *   primitivas de colas, y main de prueba.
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

#define MAXV 100      /* AÑADIDO: vértices de 0 a MAXV-1 (valor supuesto) */
int Anterior[MAXV];   /* AÑADIDO: Anterior[w] = vértice desde el que se llegó a w */

/* Fragmento del libro (página 386), que indica cómo cambiar el bucle
   principal del recorrido en anchura del 16.3:

      Fin = False;
      while (!EsVaciaC(C1) && !Fin)
      {
        if(!PerteneceVertice(Visitados,dato))
        {
          AnadeC(&C1,dato.v);
          AnadeC(C,dato.v);
          AnadeVertice(&Visitados,dato);
          if(dato.v == v1)
            fin = True;
        }
      }
*/

/* Recorrido en anchura del 16.3 con el cambio del libro (Fin).
   Devuelve True si hay camino de v a v1. */
int CaminoMinimo(ListaG *G, int v, int v1, Cola *C)
{

    Cola C1;
    ItemG dato;
    ListaAdy *Ady;
    ListaG *Visitados, *Ant,*Pos;
    int Fin;          /* True cuando se visita v1 */
    int PrimeroAnt;   /* AÑADIDO: vértice sacado de la cola */
    VaciaC(C);
    VaciaC(&C1);
    AnadeC(&C1,v);
    AnadeC(C,v);
    Inicializa(&Visitados);
    dato.v = v;
    AnadeVertice(&Visitados,dato);
    Fin = (v == v1);
    Anterior[v] = -1;   /* AÑADIDO: v no tiene anterior */
    while (!EsVaciaC(C1) && !Fin)
    {
      dato.v = PrimeroC(C1);
      PrimeroAnt = dato.v;   /* AÑADIDO: vértice que se está expandiendo */
      BorrarC(&C1);
      EncuentraPosGrafo(G,dato,&Ant,&Pos);
      if(Pos != NULL)
      {
         Ady = Pos->el.Ady;
         while (Ady != NULL)
         {
           dato.v = Ady->el.v;
           if(!PerteneceVertice(Visitados,dato))
           {
             AnadeC(&C1,dato.v);
             AnadeC(C,dato.v);
             AnadeVertice(&Visitados,dato);
             Anterior[dato.v] = PrimeroAnt;   /* AÑADIDO */
             if(dato.v == v1)
               Fin = True;
           }
           Ady = Ady->sig;
        }
      }
   }
   return Fin;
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

/* AÑADIDO: escribe el camino de v a w siguiendo Anterior hacia atrás */
void EscribeCamino(int w)
{
    if (Anterior[w] != -1)
        EscribeCamino(Anterior[w]);
    printf("%d ", w);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    ListaG *G = Grafo();   /* grafo de prueba */
    Cola C;                /* vértices visitados */
    int destinos[] = {4, 5, 1, 6};   /* v1 de prueba */
    int i;

    for (i = 0; i < 4; i++)
    {
        if (CaminoMinimo(G, 2, destinos[i], &C))
        {
            printf("Camino mínimo de 2 a %d: ", destinos[i]);
            EscribeCamino(destinos[i]);
        }
        else
            printf("No hay camino de 2 a %d", destinos[i]);
        printf(" (visitados: ");
        while (!EsVaciaC(C))
        {
            printf("%d ", PrimeroC(C));
            BorrarC(&C);
        }
        printf(")\n");
    }
    return 0;
}
