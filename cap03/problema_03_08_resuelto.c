/*
 * Problema 3.8 (resuelto) - Capítulo 3, "Problemas avanzados"
 * Páginas 45-47
 *
 * Enunciado:
 *   Escribir las primitivas de gestión de una pila implementada con un array.
 *
 * El libro da las primitivas sin main. Se añade un main de prueba (AÑADIDO).
 * El texto extraído muestra "P->cima— —;": es el operador -- (decremento).
 */
#include <stdio.h>
#include <stdlib.h>   /* exit */

#define MaxPila 100   /* capacidad máxima de la pila */

typedef float TipoElemento;   /* tipo de los datos guardados */

/* Pila sobre array: cima es el índice del último elemento añadido
   (-1 si está vacía). Los índices válidos de A van de 0 a MaxPila-1. */
typedef struct
{
    TipoElemento A[MaxPila];
    int cima;
} Pila;

int EsVaciaP(Pila P);
void VaciaP(Pila *P);
int EstallenaP(Pila P);
void AnadeP(Pila *P, TipoElemento e);
TipoElemento PrimeroP(Pila P);
void BorrarP(Pila *P);

/* Vacía si la cima es -1. */
int EsVaciaP(Pila P)
{
    return P.cima == -1;
}

/* Crea la pila vacía. Recibe puntero porque modifica la pila. */
void VaciaP(Pila *P)
{
    P->cima = -1;
}

/* Llena si la cima está en la última posición del array. */
int EstallenaP(Pila P)
{
    return P.cima == MaxPila - 1;
}

/* Añade e en la cima. Termina el programa si la pila está llena. */
void AnadeP(Pila *P, TipoElemento e)
{
    if (EstallenaP(*P))
    {
        puts("Desbordamiento pila");
        exit(1);
    }
    P->cima++;
    P->A[P->cima] = e;
}

/* Devuelve el elemento de la cima sin quitarlo. */
TipoElemento PrimeroP(Pila P)
{
    TipoElemento Aux;   /* copia del elemento de la cima */
    if (EsVaciaP(P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    Aux = P.A[P.cima];
    return Aux;
}

/* Quita el elemento de la cima: basta con bajar el índice. */
void BorrarP(Pila *P)
{
    if (EsVaciaP(*P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    P->cima--;
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    Pila P;   /* pila de prueba */
    VaciaP(&P);
    AnadeP(&P, 1.5f);
    AnadeP(&P, 2.5f);
    AnadeP(&P, 3.5f);
    /* Debe salir en orden inverso: 3.5 2.5 1.5 */
    while (!EsVaciaP(P))
    {
        printf("%.1f ", PrimeroP(P));
        BorrarP(&P);
    }
    printf("\n");
    return 0;
}
