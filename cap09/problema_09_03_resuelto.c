/*
 * Problema 9.3 (resuelto) - Capítulo 9, "Problemas básicos"
 * Páginas 203-205
 *
 * Enunciado:
 *   Escribir funciones para generar aleatoriamente una lista circular
 *   simplemente enlazada y eliminar un elemento de una lista circular.
 *
 * Análisis (libro):
 *   - NuevoNodoLc: crea un nodo con el dato (apuntándose a sí mismo).
 *   - InsertaListaCircular: inserta como último elemento y mueve Ultimo;
 *     así el primero siempre es Ultimo->sig.
 *   - GeneraPorElFinalLc: crea la lista con números aleatorios hasta que
 *     sale un 0.
 *   - EliminarLc: busca la primera aparición sin dar más de una vuelta y
 *     la borra: si era el único nodo la lista queda vacía; si era el
 *     apuntado por Ultimo hay que mover Ultimo; siempre se "puentea".
 *
 * CAMBIO: randomize() y random(n) son de Turbo C; se usan
 *   srand(time(NULL)) y rand() % n.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 1000               /* los datos van de 0 a MAX - 1 */

typedef int Telemento;
typedef struct NuevoNodo
{
    Telemento el;              /* dato */
    struct NuevoNodo *sig;     /* siguiente (el último apunta al primero) */
} NodoLc;

NodoLc *NuevoNodoLc(Telemento el)
{
    NodoLc *nn;
    nn = (NodoLc *)malloc(sizeof(NodoLc));
    nn->el = el;
    nn->sig = nn;              /* lista circular de un solo nodo */
    return nn;
}

void InsertaListaCircular(NodoLc **Ultimo, Telemento el)
{
    NodoLc *nn;
    nn = NuevoNodoLc(el);
    if (*Ultimo != NULL)       /* se engancha entre el último y el primero */
    {
        nn->sig = (*Ultimo)->sig;
        (*Ultimo)->sig = nn;
    }
    *Ultimo = nn;
}

void GeneraPorElFinalLc(NodoLc **Ultimo)
{
    Telemento d;               /* dato aleatorio; 0 termina */
    NodoLc *p;
    p = NULL;
    srand((unsigned)time(NULL));            /* CAMBIO: randomize() */
    for (d = rand() % MAX; d;)              /* CAMBIO: random(MAX) */
    {
        InsertaListaCircular(&p, d);
        d = rand() % MAX;
    }
    *Ultimo = p;
}

void EliminarLc(NodoLc **Ultimo, Telemento el)
{
    NodoLc *Puntero, *p;       /* anterior al nodo examinado y nodo a borrar */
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
        p = Puntero->sig;
        if (*Ultimo == (*Ultimo)->sig)       /* solo hay un dato */
            *Ultimo = NULL;
        else
        {
            if (p == *Ultimo)
                *Ultimo = Puntero;
            Puntero->sig = p->sig;
        }
        free(p);
    }
}

/* AÑADIDO: escribe la lista empezando por el primero (Ultimo->sig) */
static void Mostrar(NodoLc *Ultimo)
{
    NodoLc *p;
    int n = 0;
    if (Ultimo != NULL)
    {
        p = Ultimo->sig;
        do
        {
            printf("%d ", p->el);
            p = p->sig;
            n++;
        } while (p != Ultimo->sig);
    }
    printf("(%d datos)\n", n);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    NodoLc *L = NULL;
    int i;
    for (i = 1; i <= 5; i++)
        InsertaListaCircular(&L, i * 10);
    Mostrar(L);                 /* 10 20 30 40 50 */
    EliminarLc(&L, 10);         /* primero */
    EliminarLc(&L, 50);         /* último: mueve Ultimo */
    EliminarLc(&L, 30);
    EliminarLc(&L, 99);         /* no está */
    Mostrar(L);                 /* 20 40 */
    EliminarLc(&L, 20);
    EliminarLc(&L, 40);
    Mostrar(L);                 /* vacía */
    GeneraPorElFinalLc(&L);
    printf("lista aleatoria: ");
    Mostrar(L);
    return 0;
}
