/*
 * Problema 10.1 (resuelto) - Capítulo 10, "Problemas resueltos básicos"
 * Páginas 225-226
 *
 * Enunciado:
 *   Escribir las primitivas de gestión de una pila implementada con una
 *   lista simplemente enlazada.
 *
 * Análisis (libro): la pila es una lista simplemente enlazada.
 *   - VaciaP: crea la pila vacía (P = NULL).
 *   - EsVaciaP: la pila está vacía cuando P vale NULL.
 *   - AnadeP: crea un nodo con el elemento y lo pone primero de la lista.
 *   - PrimeroP: si la pila no está vacía devuelve el dato del primer nodo.
 *   - BorrarP: si no está vacía borra el primer nodo (el último que entró).
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef float TipoElemento;    /* tipo de los datos de la pila */
typedef struct UnNodo
{
    TipoElemento e;            /* dato */
    struct UnNodo *sig;        /* nodo de debajo */
} Nodo;
typedef Nodo Pila;             /* la pila es un puntero a su cima */

int EsVaciaP(Pila *P)
{
    return P == NULL;
}

void VaciaP(Pila **P)
{
    *P = NULL;
}

/* Añade e en la cima (primer nodo de la lista) */
void AnadeP(Pila **P, TipoElemento e)
{
    Nodo *NuevoNodo;
    NuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    NuevoNodo->e = e;
    NuevoNodo->sig = (*P);
    *P = NuevoNodo;
}

/* Devuelve la cima sin quitarla */
TipoElemento PrimeroP(Pila *P)
{
    TipoElemento Aux;
    if (EsVaciaP(P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    Aux = P->e;
    return Aux;
}

/* Quita la cima */
void BorrarP(Pila **P)
{
    Pila *NuevoNodo;           /* nodo que se libera */
    if (EsVaciaP(*P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    NuevoNodo = (*P);
    (*P) = NuevoNodo->sig;
    free(NuevoNodo);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Pila *P;
    int i;
    VaciaP(&P);
    for (i = 1; i <= 4; i++)
        AnadeP(&P, i * 1.5f);          /* apila 1.5 3 4.5 6 */
    while (!EsVaciaP(P))               /* desapila: 6 4.5 3 1.5 */
    {
        printf("%g ", PrimeroP(P));
        BorrarP(&P);
    }
    printf("\nvacía: %d\n", EsVaciaP(P));
    BorrarP(&P);                       /* error: pila vacía, termina con exit(1) */
    return 0;
}
