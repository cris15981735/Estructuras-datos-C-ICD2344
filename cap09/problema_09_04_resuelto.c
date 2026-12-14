/*
 * Problema 9.4 (resuelto) - Capítulo 9, "Problemas básicos"
 * Páginas 205-207
 *
 * Enunciado:
 *   Escribir funciones para generar aleatoriamente una lista circular
 *   doblemente enlazada y eliminar un elemento de la lista .
 *
 * Análisis (libro): GeneraPorElFinalLDc crea la lista circular doble con
 * números aleatorios (hasta que sale 0), insertando por el final; Ultimo
 * apunta al último nodo añadido, así el primero es Ultimo->sig. EliminarLDc
 * busca la primera aparición sin dar más de una vuelta y la borra: si era
 * el único nodo la lista queda vacía; si era el apuntado por Ultimo se
 * mueve Ultimo; siempre se "puentea" el nodo.
 *
 * Correcciones:
 *   - Al crear el primer nodo el libro no inicializa sig ni ant; en la
 *     segunda inserción se usa (*Ultimo)->sig con un valor basura y el
 *     programa se cae. El primer nodo debe apuntarse a sí mismo en los dos
 *     sentidos (como hace NuevoNodoLc en el 9.3).
 * CAMBIO: randomize() y random(n) pasan a srand(time(NULL)) y rand() % n.
 * AÑADIDO: main de prueba. Para probar la eliminación con datos conocidos
 *   se añade una función que inserta un dato dado, con los mismos enlaces
 *   que el bucle del libro.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define Max 1000               /* los datos van de 0 a Max - 1 */

typedef int Telemento;
typedef struct NuevoNodo
{
    Telemento el;              /* dato */
    struct NuevoNodo *sig, *ant;   /* siguiente y anterior (circular) */
} NodoLDc;

void GeneraPorElFinalLDc(NodoLDc **Ultimo)
{
    Telemento dato;            /* dato aleatorio; 0 termina */
    NodoLDc *NuevoN;
    *Ultimo = NULL;
    srand((unsigned)time(NULL));          /* CAMBIO: randomize() */
    for (dato = rand() % Max; dato;)      /* CAMBIO: random(Max) */
    {
        NuevoN = (NodoLDc *)malloc(sizeof(NodoLDc));
        NuevoN->el = dato;
        if (*Ultimo != NULL)   /* entre el último y el primero */
        {
            NuevoN->sig = (*Ultimo)->sig;
            NuevoN->ant = *Ultimo;
            (*Ultimo)->sig->ant = NuevoN;
            (*Ultimo)->sig = NuevoN;
        }
        else                   /* CORRECCIÓN: primer nodo, apunta a sí mismo */
        {
            NuevoN->sig = NuevoN;
            NuevoN->ant = NuevoN;
        }
        *Ultimo = NuevoN;
        dato = rand() % Max;
    }
}

void EliminarLDc(NodoLDc **Ultimo, Telemento el)
{
    NodoLDc *Puntero, *paborrar;   /* anterior al examinado y nodo a borrar */
    int Encontrado = 0;
    Puntero = *Ultimo;
    if (Puntero == NULL)
        return;
    /* búsqueda mientras no encontrado y no de la vuelta */
    while ((Puntero->sig != *Ultimo) && (!Encontrado))
    {
        Encontrado = (Puntero->sig->el == el);
        if (!Encontrado)
            Puntero = Puntero->sig;
    }
    Encontrado = (Puntero->sig->el == el);   /* aquí se debe encontrar el dato */
    if (Encontrado)
    {
        paborrar = Puntero->sig;
        if (*Ultimo == (*Ultimo)->sig)       /* solo hay un dato */
            *Ultimo = NULL;
        else
        {
            if (paborrar == *Ultimo)
                *Ultimo = Puntero;
            Puntero->sig = paborrar->sig;
            paborrar->sig->ant = Puntero;
        }
        free(paborrar);
    }
}

/* AÑADIDO: inserta dato por el final, con los mismos enlaces que el libro */
static void InsertaFinal(NodoLDc **Ultimo, Telemento dato)
{
    NodoLDc *NuevoN = (NodoLDc *)malloc(sizeof(NodoLDc));
    NuevoN->el = dato;
    if (*Ultimo != NULL)
    {
        NuevoN->sig = (*Ultimo)->sig;
        NuevoN->ant = *Ultimo;
        (*Ultimo)->sig->ant = NuevoN;
        (*Ultimo)->sig = NuevoN;
    }
    else
        NuevoN->sig = NuevoN->ant = NuevoN;
    *Ultimo = NuevoN;
}

/* AÑADIDO: escribe la lista hacia delante y hacia atrás y cuenta nodos */
static void Mostrar(NodoLDc *Ultimo, int todo)
{
    NodoLDc *p;
    int n = 0;
    if (Ultimo != NULL)
    {
        p = Ultimo->sig;
        do { if (todo) printf("%d ", p->el); p = p->sig; n++; } while (p != Ultimo->sig);
        if (todo)
        {
            printf("/ ");
            p = Ultimo;
            do { printf("%d ", p->el); p = p->ant; } while (p != Ultimo);
        }
    }
    printf("(%d datos)\n", n);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    NodoLDc *L = NULL;
    int i;
    for (i = 1; i <= 5; i++)
        InsertaFinal(&L, i * 10);
    Mostrar(L, 1);
    EliminarLDc(&L, 10);
    EliminarLDc(&L, 50);
    EliminarLDc(&L, 30);
    EliminarLDc(&L, 99);
    Mostrar(L, 1);              /* 20 40 / 40 20 */
    GeneraPorElFinalLDc(&L);
    printf("lista aleatoria: ");
    Mostrar(L, 0);
    if (L != NULL)
    {
        int primero = L->sig->el;   /* se borra el primero de la lista aleatoria */
        EliminarLDc(&L, primero);
        printf("tras borrar %d: ", primero);
        Mostrar(L, 0);
    }
    return 0;
}
