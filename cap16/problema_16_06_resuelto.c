/*
 * Problema 16.6 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 383-385
 *
 * Enunciado:
 *   Escribir un programa que compruebe si un grafo leído del teclado tiene
 *   circuitos mediante el siguiente algoritmo:
 *   1) Obtener los sucesores de todos los nodos. 2) Buscar un nodo sin
 *   sucesores y tachar ese nodo donde aparezca. 3) Se continúa este proceso
 *   hasta que sea posible. 4) Si todos los nodos pueden tacharse el grafo no
 *   tiene circuito.
 *
 * Análisis (libro): Se leen los arcos de la entrada hasta que se lea un
 *   arco con valores (-1,-1). Se implementa el grafo con un array de listas
 *   de adyacencias ordenadas crecientemente, que es otra posible forma de
 *   implentar un grafo. Se usan las funciones InsertarArco que inserta un
 *   arco en el grafo, y BorrarTodos que borra un vértice de todas las
 *   listas de adyacencias del grafo.
 *
 * CAMBIO: void main(void) -> int main(void) con return 0.
 *
 * CORRECCIÓN: "if (! EsVacioGrafo)" usa el nombre de la función sin
 *   llamarla (siempre es falso, así que siempre diría que hay circuito) y
 *   además con la condición invertida: no hay circuitos cuando, tras
 *   tachar, el grafo queda vacío. Se pone "if (EsVacioGrafo())".
 *
 * CORRECCIÓN: "I = 0;" -> "i = 0;" (C distingue mayúsculas).
 *
 * AÑADIDO: declaraciones y funciones que el libro no escribe (ver abajo),
 *   prototipos y salto de línea final en la salida.
 *
 * Prueba (AÑADIDO): con los arcos 0 1, 1 2, 2 0, 2 3 escribe "hay circuito
 *   0 1 20" (el circuito 0 1 2 0; el último printf del libro no deja
 *   espacio antes del vértice final, OBSERVACIÓN que se conserva); con 0 1,
 *   1 2, 0 2 escribe "no hay circuitos".
 */
#include <stdio.h>
#include <stdlib.h>

/* AÑADIDO: el libro dice "Sólo se escribe la función main() y las dos
   funciones mas interesantes"; las declaraciones y funciones que faltan
   (n, True/False, tipos, Lg, LeeArco, EsVacioGrafo y prototipos) se
   escriben aquí con los nombres que usa el código. */
#define n 10          /* número máximo de vértices: 0..n-1 (valor supuesto) */
#define True 1
#define False 0

typedef struct ListaAdy
{
    int Adyacente;             /* vértice sucesor */
    struct ListaAdy *Sig;      /* siguiente de la lista ordenada */
} ListaAdy;

typedef struct
{
    int x, y;                  /* arco x->y */
} Arco;

ListaAdy *Lg[n];               /* Lg[i]: lista de sucesores del vértice i */

void InsertarArco(ListaAdy **Inicio, int Ver);
void BorrarTodos(int v);

/* Lee un arco "x y"; devuelve 0 al leer -1 -1 (o si la entrada termina
   o el arco está fuera de 0..n-1). */
int LeeArco(int *x, int *y)
{
    printf("Arco (x y), -1 -1 para terminar: ");
    if (scanf("%d %d", x, y) != 2 || *x == -1 || *y == -1)
        return 0;
    if (*x < 0 || *x >= n || *y < 0 || *y >= n)
    {
        printf("Vértice fuera de rango; fin de la lectura\n");
        return 0;
    }
    return 1;
}

/* Devuelve True si todas las listas de sucesores están vacías. */
int EsVacioGrafo(void)
{
    int i;
    for (i = 0; i < n; i++)
        if (Lg[i] != NULL)
            return False;
    return True;
}

/* Libro: "Sólo se escribe la función main() y las dos funciones mas
   interesantes: InsertarArco() y BorrarTodos()." */
int main(void)   /* CAMBIO: void main(void) */
{
  /* implementa el alogoritmo definido en el ejercicio*/
  int Visita[n];     /* Visita[i]: el vértice i ya se ha tachado */
  int PuedoSeguir;   /* se ha tachado algún vértice en esta vuelta */
  int i;             /* vértice */
  Arco a;            /* arco leído */
  for (i = 0; i < n; i++)
  {
    Lg[i] = NULL;
    Visita[i] = False;
  }
  while (LeeArco(&a.x,&a.y))
    InsertarArco(&(Lg[a.x]), a.y);
  PuedoSeguir = True;
  while (PuedoSeguir)
  {
       i = 0;
       PuedoSeguir = False;
      while ((i < n) && ( !PuedoSeguir))
           if((Lg[i] == NULL)&& (! Visita[i]))
         {
                Visita[i] = True;

                 BorrarTodos(i);
             PuedoSeguir = True;
           }
           else
            i ++;
       }
     if (EsVacioGrafo())   /* CORRECCIÓN: if (! EsVacioGrafo) */
        printf(" no hay circuitos");
     else
     {
         printf(" hay circuito ");
         for (i = 0; i < n; i++)
            Visita[i] = False;
         i = 0;   /* CORRECCIÓN: I = 0; */
         while (Lg[i] == NULL)
         i++;
         do
         {
            printf(" %d",i);
            Visita[i] = True;
               i = Lg[i]->Adyacente;
           }
           while (! Visita[i]);
               printf("%d",i);
     }
     printf("\n");   /* AÑADIDO */
     return 0;        /* CAMBIO */
 }

 void InsertarArco( ListaAdy **Inicio, int Ver)
 {
    /* inserta en la lista de adyacencia ordenada dada por inicio el nuevo nodo Ver */
    int Encontrado;
    ListaAdy *Nuevo, *p, *q;
    Nuevo = (ListaAdy*)malloc(sizeof(ListaAdy));
    Nuevo -> Adyacente = Ver;
    p = *Inicio;
    Encontrado = False;
    while ((p != NULL) && (! Encontrado))
       if (p->Adyacente > Ver)
       Encontrado = True;
       else
       {
         q = p;
         p = p->Sig;
       }
    if (p == *Inicio)
    { /* se inserta al comienzo de la lista. Puede que se vacía*/
           Nuevo->Sig = *Inicio;
           *Inicio = Nuevo;
    }
    else
    { /* Se inserta en el centro o al final de la lista*/
           Nuevo->Sig = p;

            q->Sig = Nuevo;
   }
}
void BorrarTodos(int v)
{
    /* Elimina el vértice v de la lista de sucesores de todos los nodos */
    ListaAdy *p, *L;
    int i, Encontrado;
    for (i = 0; i < n; i++)
      if (i != v)
      {
         L = Lg[i];
         if (L != NULL)
         {
            Encontrado= False;
             while ((L != NULL) && (! Encontrado))
               if (L->Adyacente == v)
                 Encontrado = True;
               else
               {
                 p = L;
                 L = L->Sig;
               }
              if (Encontrado)
           { /* eliminar vértice*/
              if (L == Lg[i])
                Lg[i] = L->Sig;                     /* se elimina el primero de la lista*/
               else
                p->Sig = L->Sig;                   /* Se elimina en el centro o al final*/
              free(L);
           }
       }
     }
  }
