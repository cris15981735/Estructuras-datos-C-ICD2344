/*
 * Problema 8.4 (resuelto) - Capítulo 8, "Problemas básicos"
 * Páginas 181-182
 *
 * Enunciado:
 *   Escribir una función que reciba como parámetro dos listas enlazadas
 *   ordenadas crecientemente y de como resultado otra lista enlazada
 *   ordenada que sea mezcla de las dos.
 *
 * Análisis (libro): se usa un nodo ficticio apuntado por Primero para que
 * toda inserción sea al final de la lista mezcla; Ultimo apunta siempre al
 * último nodo. Puntero1 y Puntero2 avanzan por L1 y L2: el primer while
 * copia el menor de los dos hasta que una lista se acaba, y los dos while
 * siguientes copian lo que queda. Al final se elimina el nodo ficticio.
 * Usa las declaraciones del 8.1 y NuevoNodo del 8.2.
 *
 * Correcciones:
 *   - "L3 = Primero->Sig;" asigna un Nodo* a un Nodo** (aviso de tipos
 *     incompatibles) y el resultado no llega al llamador. Debe ser *L3.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones del 8.1 y NuevoNodo del 8.2 */
typedef int Telemento;
typedef struct Registro
{
    Telemento e;              /* dato del nodo */
    struct Registro *Sig;     /* siguiente nodo */
} Nodo;

Nodo *NuevoNodo(Telemento e)
{
    Nodo *nn;
    nn = (Nodo *)malloc(sizeof(Nodo));
    nn->e = e;
    nn->Sig = NULL;
    return nn;
}
/* FIN DEPENDENCIA */

void MezclarListasOrdenadas(Nodo *L1, Nodo *L2, Nodo **L3)
{
    Nodo *Puntero1, *Puntero2;   /* recorren L1 y L2 */
    Nodo *Primero, *Ultimo;      /* nodo ficticio y último de la mezcla */
    Nodo *NodoNuevo;             /* nodo que se añade */
    NodoNuevo = NuevoNodo(-32767);   /* nodo ficticio */
    Primero = NodoNuevo;
    Ultimo = NodoNuevo;
    Puntero1 = L1;
    Puntero2 = L2;
    while (Puntero1 && Puntero2)     /* quedan datos en las dos */
        if (Puntero1->e < Puntero2->e)
        {
            NodoNuevo = NuevoNodo(Puntero1->e);
            Ultimo->Sig = NodoNuevo;
            Ultimo = NodoNuevo;
            Puntero1 = Puntero1->Sig;
        }
        else
        {
            NodoNuevo = NuevoNodo(Puntero2->e);
            Ultimo->Sig = NodoNuevo;
            Ultimo = NodoNuevo;
            Puntero2 = Puntero2->Sig;
        }
    while (Puntero1)                 /* resto de L1 */
    {
        NodoNuevo = NuevoNodo(Puntero1->e);
        Ultimo->Sig = NodoNuevo;
        Ultimo = NodoNuevo;
        Puntero1 = Puntero1->Sig;
    }
    while (Puntero2)                 /* resto de L2 */
    {
        NodoNuevo = NuevoNodo(Puntero2->e);
        Ultimo->Sig = NodoNuevo;
        Ultimo = NodoNuevo;
        Puntero2 = Puntero2->Sig;
    }
    *L3 = Primero->Sig;   /* CORRECCIÓN: el libro pone L3 = ...; la lista comienza en el siguiente de Primero */
    free(Primero);
}

/* AÑADIDO: crea una lista con los n datos de v, en ese orden */
static Nodo *Crear(const int v[], int n)
{
    Nodo *L = NULL;
    while (n > 0)
    {
        Nodo *p = NuevoNodo(v[--n]);
        p->Sig = L;
        L = p;
    }
    return L;
}

/* AÑADIDO: escribe la lista */
static void Mostrar(Nodo *L)
{
    for (; L != NULL; L = L->Sig)
        printf("%d ", L->e);
    printf("\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    int a[] = {1, 4, 6, 10}, b[] = {2, 3, 6, 12, 15};   /* datos ordenados */
    Nodo *L1 = Crear(a, 4), *L2 = Crear(b, 5), *L3;
    MezclarListasOrdenadas(L1, L2, &L3);
    Mostrar(L3);   /* 1 2 3 4 6 6 10 12 15 */
    MezclarListasOrdenadas(NULL, L2, &L3);
    Mostrar(L3);   /* 2 3 6 12 15 */
    return 0;
}
