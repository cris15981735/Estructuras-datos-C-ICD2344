/*
 * Problema 16.9 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 387-388
 *
 * Enunciado:
 *   Escribir un algoritmo para encontrar las componentes fuertemente conexas
 *   de un grafo dirigido.
 *
 * Análisis (libro): Para calcular las componentes fuertemente conexas de un
 *   grafo se puede usar entre otros el siguiente algoritmo: 1. Obtener el
 *   conjunto de descendientes (suceseores) de un vértice de partida v, que
 *   se denomina D(v). 2. Obtener el conjunto de ascendientes (predecesores)
 *   de v, que se denomina A(v). 3. Los vértices comunes que tiene D(v) y
 *   A(v) es el conjunto de vértices de la componente fuertemente conexa a
 *   la que pertenece el vértice v. 4. Si no es un grafo fuertemente conexo
 *   se selecciona un vértice cualquiera w que no esté en ninguna componente
 *   fuerte de las encontradas (w ∉ D(v) ∩ A(v)) y se procede de la misma
 *   manera, es decir se repite los pasos 1, 2, y 3 hasta obtener todas las
 *   componentes fuertes del grafo. En la implementación del algoritmo en el
 *   paso 1 se realiza un recorrido en anchura del grafo G a partir del
 *   vértice v. Para el paso 2 hay que proceder en primer lugar a construir
 *   otro grafo dirigido Ginvertido que sea el resultante de invertir las
 *   direcciones (sentidos) de todos los arcos de G, y a continuación
 *   proceder como en el paso 1. Se codifican las funciones InvierteGrafo,
 *   FuertementeConexa, y ComponentesFuertes que resuelven el problema. Se
 *   usa el Ejercicio 16.8 y una constante entera n tal que los vértices del
 *   grafo varían entre 0 y n-1.
 *
 * CORRECCIÓN: "Gauss = G;" -> "Gaux = G;" y "Gaux! = NULL" -> "Gaux !=
 *   NULL" (no compilan).
 *
 * CORRECCIÓN: en el segundo while de InvierteGrafo falta "Gaux =
 *   Gaux->sig;": el bucle no termina. Se añade.
 *
 * OBSERVACIÓN: FuertementeConexa usa Conexa del 16.8, que también escribe
 *   "Componente conexa" y los vértices de los dos recorridos (descendientes
 *   y ascendientes); después escribe la componente fuerte con printf("%d")
 *   sin separador. La salida es confusa, pero se conserva. Tiene la misma
 *   limitación que el 16.8 si los vértices no son 0, 1, 2, ...
 *   consecutivos.
 *
 * AÑADIDO: DEPENDENCIA con 16.2, colas, Conjunto, el recorrido en anchura
 *   del 16.3 y las funciones del 16.8, y main de prueba.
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

/* Funciones del problema 16.8 (con su corrección) */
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

/* FIN DEPENDENCIA */

void InvierteGrafo(ListaG *G,ListaG **Ginvertido)
{
  ItemG dato;
  Arco arc;
  ListaG *Gaux,*GauxInvertido; ListaAdy *Ady ;
  Gaux = G;   /* CORRECCIÓN: Gauss = G; */
  GauxInvertido = NULL;
  while (Gaux != NULL)   /* CORRECCIÓN: Gaux! = NULL */
  {

       dato.v = Gaux->el.v;
       dato.Ady = NULL;
       AnadeVertice(&GauxInvertido,dato);
       Gaux = Gaux->sig;
     }
     Gaux = G;
     while(Gaux != NULL)
     {
       Ady = (Gaux->el.Ady);
       arc.v = Gaux->el.v;
       while(Ady != NULL)
       {
         arc.u = Ady->el.v;
         arc.valor = Ady->el.valor;
         AnadeArco(&GauxInvertido,arc);
         Ady = Ady->sig;
       }
       Gaux = Gaux->sig;   /* CORRECCIÓN: faltaba avanzar */
     }
     *Ginvertido = GauxInvertido;
 }

 void FuertementeConexa(ListaG *G, ListaG *Ginvertido, int v, Conjunto *Conj)
 {
   Conjunto Conj1, Conj2;
   int i;
   Conexa(G,v,&Conj1);
   Conexa(Ginvertido,v,&Conj2);
   InterseccionConj(Conj1,Conj2,Conj);
   for(i = 0; i < n; i++)
     if(PerteneceConj(i,*Conj) )
       printf("%d",i);
 }

 void ComponenetesFuertes(ListaG *G)
 {
   Conjunto ConjG, Conj1, Conj2;
   ListaG *Ginvertido;
   int v;
   PasaVerticesConjunto(G,&ConjG);
   VaciaConj(&Conj1);
   InvierteGrafo(G,&Ginvertido);
   while (DistintoConj(Conj1,ConjG))
   {
     v = 0;
     while(PerteneceConj(v,Conj1))
       v++;
     FuertementeConexa(G,Ginvertido,v,&Conj2);
     UnionConj(Conj1,Conj2,&Conj1);
   }
 }

/* AÑADIDO: main de prueba con los arcos 0->1, 1->2, 2->0, 2->3, 3->4, 4->3
   (componentes fuertes: {0,1,2} y {3,4}) */
int main(void)
{
    ListaG *G;   /* grafo */
    Arco a[] = {{0, 1, 0}, {1, 2, 0}, {2, 0, 0}, {2, 3, 0}, {3, 4, 0}, {4, 3, 0}};
    int i;

    Inicializa(&G);
    for (i = 0; i < 6; i++)
        AnadeArco(&G, a[i]);
    ComponenetesFuertes(G);
    printf("\n");
    return 0;
}
