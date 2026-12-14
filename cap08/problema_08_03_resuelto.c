/*
 * Problema 8.3 (resuelto) - Capítulo 8, "Problemas básicos"
 * Páginas 179-181
 *
 * Enunciado:
 *   Escribir funciones para: contar el número de nodos de una lista
 *   enlazada; eliminar el nodo que ocupa una posición en una lista
 *   enlazada; buscar el nodo en el que se encuentra almacenado un elemento;
 *   insertar en una lista enlazada un elemento conociendo el puntero
 *   inmediatamente anterior de donde hay que insertarlo.
 *
 * Análisis (libro): se usan las declaraciones del 8.1 y NuevoNodo del 8.2.
 *   - NumeroDeNodosDeLaLista: recorre la lista contando nodos.
 *   - EliminaPosicion: busca el nodo de la posición y lo elimina, sea o
 *     no el primero.
 *   - InsertarLista: como conoce el anterior, solo añade el nodo y mueve
 *     dos punteros.
 *   - BuscarEnLista: devuelve la primera aparición o NULL.
 * OBSERVACIÓN: las posiciones empiezan en 0. Si i es igual al número de
 *   nodos, EliminaPosicion termina con k == i y Ptr == NULL y hace Ptr->Sig
 *   (el programa se cae). Se conserva; el main no lo hace.
 * OBSERVACIÓN: el análisis dice que se usa NuevoNodo, pero InsertarLista
 *   reserva el nodo directamente; no hace falta.
 * AÑADIDO: main de prueba (crea la lista con InsertarLista tras un primer
 *   nodo).
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones del TAD Lista del problema 8.1 */
typedef int Telemento;
typedef struct Registro
{
    Telemento e;              /* dato del nodo */
    struct Registro *Sig;     /* siguiente nodo */
} Nodo;
/* FIN DEPENDENCIA */

int NumeroDeNodosDeLaLista(Nodo *L)
{
    int k = 0;   /* contador de nodos */
    Nodo *p;     /* recorre la lista */
    p = L;
    while (p != NULL)
    {
        k++;
        p = p->Sig;
    }
    return (k);
}

/* Elimina el nodo de la posición i (la primera es 0) */
void EliminaPosicion(Nodo **L, int i)
{
    int k = 0;         /* posición de Ptr */
    Nodo *Ptr, *Ant;   /* nodo actual y su anterior */
    Ptr = *L;
    Ant = NULL;
    while ((k < i) && (Ptr != NULL))
    {
        k++;
        Ant = Ptr;
        Ptr = Ptr->Sig;
    }
    if (k == i)        /* borrado */
    {
        if (Ant == NULL)   /* se borra en la primera posición */
            *L = Ptr->Sig;
        else
            Ant->Sig = Ptr->Sig;
        free(Ptr);
    }
}

void InsertarLista(Nodo *Ant, Telemento e)
{
    Nodo *Nuevo;   /* nodo que se inserta detrás de Ant */
    Nuevo = (Nodo *)malloc(sizeof(Nodo));
    Nuevo->e = e;
    Nuevo->Sig = Ant->Sig;
    Ant->Sig = Nuevo;
}

Nodo *BuscarEnLista(Nodo *L, Telemento e)
{
    Nodo *Ptr;   /* recorre la lista */
    for (Ptr = L; Ptr != NULL; Ptr = Ptr->Sig)
        if (Ptr->e == e)
            return Ptr;
    return NULL;   /* no encontrado */
}

/* AÑADIDO: escribe la lista */
static void Mostrar(Nodo *L)
{
    Nodo *p;
    for (p = L; p != NULL; p = p->Sig)
        printf("%d ", p->e);
    printf("(%d nodos)\n", NumeroDeNodosDeLaLista(L));
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Nodo *L, *p;   /* lista y nodo encontrado */
    L = (Nodo *)malloc(sizeof(Nodo));   /* primer nodo: 10 */
    L->e = 10;
    L->Sig = NULL;
    InsertarLista(L, 40);               /* 10 40 */
    InsertarLista(L, 20);               /* 10 20 40 */
    p = BuscarEnLista(L, 20);
    InsertarLista(p, 30);               /* 10 20 30 40 */
    Mostrar(L);
    printf("buscar 99: %s\n", BuscarEnLista(L, 99) == NULL ? "NULL" : "encontrado");
    EliminaPosicion(&L, 0);             /* quita 10 */
    EliminaPosicion(&L, 2);             /* quita 40 */
    EliminaPosicion(&L, 7);             /* no existe: no hace nada */
    Mostrar(L);                         /* 20 30 */
    return 0;
}
