/*
 * Problema 16.2 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 375-380
 *
 * Enunciado:
 *   Implementar las operaciones primitivas para el manejo de un grafo
 *   mediante lista de adyacencia.
 *
 * Análisis (libro): Se implementa el TAD Grafo estableciendo su estructura
 *   multienlazada de la siguiente forma. Una lista enlazada general ListaG
 *   mantiene la información de todos los vértices del grafo. Cada nodo de
 *   esta lista contiene un puntero sig al siguiente nodo de la lista y un
 *   campo el que es un registro que contiene un campo v donde almacena la
 *   información del vértice y un puntero Ady (lista de adyacencia) que
 *   apunta a una lista enlazada donde se almacenan los distintos arcos
 *   adyacentes al vértice. Cada lista de adyacencia se implementa como una
 *   lista enlazada, cuyos nodos contienen los campos sig que apunta al
 *   siguiente nodo, y el campo el que a su vez es un registro que contiene
 *   el campo v para alacenar el otro vértice del arco y el campo valor que
 *   contiene el valor del arco. Las siguientes funciones se encargan de
 *   manejar la lista de adyacencia: • La función anadeConjuntoAdy añade un
 *   nodo de la lista de adyacencia de un vértice. • La función
 *   PerteneceConjuntoAdy decide si un vértice se encuentra en la lista de
 *   adyacencia de otro vértice. • La función BorraConjuntoAdy borra un nodo
 *   de la lista de adyacencia si se encuentra en ella. • La función
 *   BorraListaAdy elimina todos los nodos de una lista de adyacencia. • La
 *   función EncuentraPosAdy encuentra dos punteros, uno al nodo que
 *   contiene un vértice y otro al nodo inmediatamente anterior. Las
 *   funciones de tratamiento general del grafo son: • Inicializa crea el
 *   grafo vacío poniendo la lista general a NULL. • AnadeVertice añade un
 *   vértice a la lista general de vértices. • AnadeArco añade un arco, para
 *   ello se asegura de que los vértices que lo componen estén en la lista
 *   general añadiéndolos previamente. • BorraArco borra un arco eliminando
 *   el vértice destino de la lista de adyacencia que emerge del vértice
 *   fuente. • BorraVertice borra un vértice de la lista general así como
 *   todos los arcos que llegan o emergen de él. • PertenceVertice decide si
 *   un vértice está en el grafo comprobando su pertenencia a la lista
 *   general. • PertenceArco decide si en arco está en el grafo.
 *
 * CORRECCIÓN: el código usa Arco, ItemAdy, ListaAdy, ItemG y ListaG sin
 *   "struct" (estilo C++), lo que no compila en C; se añaden los typedef.
 *   También se añade el prototipo de BorraListaAdy, que BorraVertice usa
 *   antes de su definición.
 *
 * OBSERVACIÓN: BorraArco no comprueba que el vértice origen exista: si no
 *   está, Pos vale NULL y se desreferencia. Se conserva.
 *
 * AÑADIDO: #include <stdio.h> y main de prueba (grafo 1->2, 1->3, 2->3,
 *   3->1).
 */
#include <stdio.h>    /* AÑADIDO: para el main de prueba */
#include <stdlib.h>
#define False 0
#define True 1
/* CORRECCIÓN: el libro usa los nombres de las estructuras sin "struct"
   (estilo C++); se declaran los typedef antes de las estructuras. */
typedef struct Arco Arco;         /* arco u->v con su valor */
typedef struct ItemAdy ItemAdy;   /* vértice destino y valor del arco */
typedef struct ListaAdy ListaAdy; /* nodo de una lista de adyacencia */
typedef struct ItemG ItemG;       /* vértice y su lista de adyacencia */
typedef struct ListaG ListaG;     /* nodo de la lista general de vértices */
void BorraListaAdy(ListaAdy ** Primero);  /* CORRECCIÓN: prototipo (se usa antes de definirse) */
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

int PertenceVertice(ListaG* Primero, ItemG dato)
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
  if(!PertenceVertice(*Primero,dato))
  {
     nuevo = (ListaG*)malloc(sizeof(ListaG));
     nuevo -> el = dato;
      nuevo -> sig = *Primero;
     *Primero= nuevo;
  }
}

void EncuentraPosAdy(ListaAdy *Primero, ItemAdy dato,ListaAdy **Ant,
                    ListaAdy **Pos)
/* en Ant y Pos retorna la dirección del nodo anterior y la posición donde se encuentra.
        Si no se encontrara, retorna en Pos el valor de NULL*/
{

    ListaAdy* ptr, *ant;
    int enc = False;
    ptr =Primero;
    ant = NULL;
    while (( !enc) && (ptr != NULL))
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

void BorraConjuntoAdy (ListaAdy** Primero, ItemAdy dato)
{
   ListaAdy* ptr, *ant;
   EncuentraPosAdy(*Primero, dato, &ant, &ptr);
   if (ptr != NULL)
   {
       if (ptr == *Primero)
         *Primero = ptr->sig;
      else
        ant -> sig = ptr->sig;
     free(ptr);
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

void BorraVertice (ListaG** Primero, ItemG dato)

{
       ListaG* ptr, *ant;
       ItemAdy dato1;
       EncuentraPosGrafo(*Primero, dato, &ant,&ptr);
       if (ptr != NULL)
       {
          if (ptr == *Primero)
            *Primero = ptr->sig;
          else
              ant -> sig = ptr->sig;
          BorraListaAdy(&(ptr->el.Ady));                      /* borra toda la deadyacencia*/
          free(ptr);
          ptr = *Primero;
          dato1.v = dato.v;
          while (ptr)                       /*borra todos los arcos que llegan al vértice v*/
          {
             BorraConjuntoAdy(&(ptr->el.Ady), dato1);
            ptr = ptr->sig;
          }
   }
}

void BorraListaAdy(ListaAdy ** Primero)
{
   ListaAdy *l, *l1;
   l = *Primero;
   while(l != NULL)
   {
      l1 = l;
      l = l->sig;
     free(l1);
   }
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

void BorraArco(ListaG **Primero,Arco arc)
{

    ItemG dato;
    ItemAdy dato1;
    ListaG *Ant,*Pos;
    dato.v = arc.u;
    dato.Ady = NULL;
    EncuentraPosGrafo(*Primero, dato,&Ant,&Pos);
    dato1.v = arc.v;
    dato1.valor=arc.valor;
    BorraConjuntoAdy(&(Pos->el.Ady), dato1);
}

int PertenceArco(ListaG *Primero, Arco arc)
{
   ItemG dato;
   ItemAdy dato1;
   ListaG *Ant,*Pos;
   ListaAdy *Ant1, *Pos1;
   dato.v = arc.u;
   dato.Ady=NULL;
   EncuentraPosGrafo(Primero, dato,&Ant,&Pos);
   dato1.v = arc.v;
   dato1.valor = arc.valor;
   if (Pos != NULL)
   {
       EncuentraPosAdy(Pos->el.Ady,dato1, &Ant1,&Pos1);
      return (Pos1 != NULL);
   }
   return(False);
}

/* AÑADIDO: escribe cada vértice con su lista de adyacencia */
void Escribe(ListaG *Primero)
{
    ListaG *p;      /* recorre la lista general */
    ListaAdy *q;    /* recorre la lista de adyacencia */
    for (p = Primero; p != NULL; p = p->sig)
    {
        printf("%d:", p->el.v);
        for (q = p->el.Ady; q != NULL; q = q->sig)
            printf(" ->%d(%.1f)", q->el.v, q->el.valor);
        printf("\n");
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    ListaG *G;                     /* grafo */
    Arco arcos[] = {{1, 2, 1.5f}, {1, 3, 2.0f}, {2, 3, 4.0f}, {3, 1, 1.0f}};
    ItemG v2 = {2, NULL};          /* vértice a borrar */
    int i;

    Inicializa(&G);
    for (i = 0; i < 4; i++)
        AnadeArco(&G, arcos[i]);
    Escribe(G);
    printf("Arco 1->3: %d, arco 3->2: %d\n", PertenceArco(G, arcos[1]),
           PertenceArco(G, (Arco){3, 2, 0}));
    BorraArco(&G, arcos[1]);
    printf("Tras borrar 1->3:\n");
    Escribe(G);
    BorraVertice(&G, v2);
    printf("Tras borrar el vértice 2 (vértice 2 está: %d):\n", PertenceVertice(G, v2));
    Escribe(G);
    return 0;
}
