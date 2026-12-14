/*
 * Problema 16.8 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 386-387
 *
 * Enunciado:
 *   Escribir un algoritmo para determinar las componentes conexas de un
 *   grafo G no dirigido.
 *
 * Análisis (libro): Para calcular las componentes conexas puede usarse
 *   entre otro el siguiente algoritmo: 1. Realizar un recorrido del grafo a
 *   partir de cualquier vértice w(se usa en la implementación un recorrdido
 *   en anchura). Los vértices visitados son guardados en el conjunto Conj2.
 *   2. Si el conjunto Conj2 es el conjunto de todos los vértices del grafo,
 *   entonces el grafo es conexo, y sólo tiene una componente conexa. 3. Si
 *   el grafo no es conexo, Conj2 es una componente conexa. 4. Se toma un
 *   vértice cualquiera no visitado, v, y se realiza de nuevo el recorrido
 *   del grafo a partir de v. Los vértices visitados en Conj2 forman otra
 *   componente conexa. 5. El algoritmo termina cuando todos los vértices
 *   del grafo han sido visitados. Se parte de un grafo G implementado
 *   mediante listas de adyacencia, según se realiza en el Eejercicio 16.2.
 *   Se usa el recorrido en anchura implementando en el Ejercicio 16.3. Se
 *   usa además una implementación de una Cola y de un Conjunto. La función
 *   PasaVerticesConjunto pone todos los vértices del grafo en un Conjunto
 *   ConjG. La función Conexa encuentra y escribe una componenete conexa a
 *   partir de un vértice v. La función Componetesconexas, itera hasta que
 *   consigue visitar todos los vértices del grafo. Se usa además la función
 *   PasaVerticesConjunto que añade los vértices del grafo al conjunto Conj.
 *
 * CORRECCIÓN: en PasaVerticesConjunto falta "G1 = G1->sig;" dentro del
 *   while: el bucle no termina. Se añade.
 *
 * OBSERVACIÓN: ComponenetesConexas (sic) prueba v = 0, 1, 2, ... hasta
 *   encontrar uno no visitado, sin comprobar que v sea un vértice del
 *   grafo. Si los vértices no son 0, 1, 2, ... consecutivos, recorre un
 *   vértice inexistente y el bucle no termina. Se conserva (el main de
 *   prueba usa vértices consecutivos).
 *
 * OBSERVACIÓN: Conexa escribe "Componente conexa" sin salto de línea antes,
 *   así que cada título sale pegado a la componente anterior (ver salida).
 *   Se conserva.
 *
 * OBSERVACIÓN: el grafo es no dirigido pero AnadeArco del 16.2 añade arcos
 *   dirigidos; en la prueba se añade cada arista en los dos sentidos.
 *
 * AÑADIDO: DEPENDENCIA con 16.2, las colas, el Conjunto y el recorrido en
 *   anchura del 16.3, y main de prueba.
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

/* DEPENDENCIA AÑADIDA: el libro usa "una implementación de un Conjunto"
   sin escribirla; se implementa con un array lógico de n elementos. */
#define n 20   /* los vértices van de 0 a n-1 (valor supuesto) */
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
void UnionConj(Conjunto A, Conjunto B, Conjunto *C)
{
    int i;
    for (i = 0; i < n; i++)
        C->e[i] = A.e[i] || B.e[i];
}
void InterseccionConj(Conjunto A, Conjunto B, Conjunto *C)
{
    int i;
    for (i = 0; i < n; i++)
        C->e[i] = A.e[i] && B.e[i];
}

/* Recorrido en anchura del problema 16.3 */
void RecorridoEnAnchura(ListaG *G, int v, Cola *C)
{

    Cola C1;
    ItemG dato;
    ListaAdy *Ady;
    ListaG *Visitados, *Ant,*Pos;
    VaciaC(C);
    VaciaC(&C1);
    AnadeC(&C1,v);
    AnadeC(C,v);
    Inicializa(&Visitados);
    dato.v = v;
    AnadeVertice(&Visitados,dato);
    while (!EsVaciaC(C1))
    {
      dato.v = PrimeroC(C1);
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
           }
           Ady = Ady->sig;
        }
      }
   }
}
/* FIN DEPENDENCIA */

void PasaVerticesConjunto(ListaG *G, Conjunto *Conj)
{
  int v;
  ListaG *G1;
  VaciaConj(Conj);
  G1 = G;
  while(G1 != NULL)
  {
    v = G1->el.v;
    AnadeConj(v,Conj);
    G1 = G1->sig;   /* CORRECCIÓN: faltaba avanzar */
  }
}

void Conexa(ListaG *G, int v, Conjunto *Conj)
{
  Cola C ;
  int u;
  RecorridoEnAnchura(G,v,&C);
  VaciaConj(Conj);
  printf("Componente conexa\n");
  while (! EsVaciaC(C))
  {
    u = PrimeroC(C);

       BorrarC(&C);
       printf(" %d", u);
       AnadeConj(u,Conj);
   }
}

void ComponenetesConexas(ListaG *G)
{
 Conjunto ConjG, Conj1, Conj2;
 int v;
 PasaVerticesConjunto(G,&ConjG);
 VaciaConj(&Conj1);
 while (DistintoConj(Conj1,ConjG))
 {
   v = 0 ;
   while(PerteneceConj(v,Conj1))
     v++;
   Conexa(G,v,&Conj2);
   UnionConj(Conj1,Conj2,&Conj1);
 }
}

/* AÑADIDO: main de prueba con las aristas 0-1, 1-2, 3-4, 5-5 (tres
   componentes: {0,1,2}, {3,4} y {5}) */
int main(void)
{
    ListaG *G;   /* grafo */
    int a[][2] = {{0, 1}, {1, 2}, {3, 4}, {5, 5}};   /* aristas */
    int i;
    Arco arc;    /* arco que se añade */

    Inicializa(&G);
    for (i = 0; i < 4; i++)
    {
        arc.u = a[i][0]; arc.v = a[i][1]; arc.valor = 0;
        AnadeArco(&G, arc);
        arc.u = a[i][1]; arc.v = a[i][0];
        AnadeArco(&G, arc);
    }
    ComponenetesConexas(G);
    printf("\n");
    return 0;
}
