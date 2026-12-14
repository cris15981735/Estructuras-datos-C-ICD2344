/*
 * Problema 10.5 (resuelto) - Capítulo 10, "Problemas resueltos avanzados"
 * Páginas 232-234
 *
 * Enunciado:
 *   Eliminar la recursividad del problema de las Torres de Hanoi.
 *
 * Análisis (libro): hay que llevar n discos de la varilla Origen a la
 * Destino usando la Auxiliar, moviendo un disco cada vez y sin poner uno
 * sobre otro más pequeño. Si n = 1 se lleva directamente; si n > 1 se
 * llevan n-1 de Origen a Auxiliar, uno de Origen a Destino y n-1 de
 * Auxiliar a Destino. Para la versión no recursiva (Hanoinr) se usa una
 * pila cuyos elementos guardan n, d (desde), h (hasta), u (usa) y un
 * estado: uno y dos representan las dos llamadas recursivas.
 *   - Se apila la llamada inicial con estado uno.
 *   - Mientras la pila no esté vacía se saca la cima:
 *     estado uno: si n == 1 se mueve el disco; si no, se apila el mismo
 *     elemento con estado dos y encima la llamada (n-1, d, u, h) con
 *     estado uno.
 *     estado dos: se mueve el disco n de d a h y se apila (n-1, u, h, d)
 *     con estado uno.
 * El libro muestra en figuras los pasos para n = 3 (no se transcriben).
 *
 * Correcciones:
 *   - "Estados estado;" y "typedef elemento TipoDato;" son C++: en C hace
 *     falta "enum Estados" y "struct elemento". Se usa typedef.
 * CAMBIO: "void main" pasa a "int main".
 * AÑADIDO: la pila (el libro dice que la omite) es la del 10.1 con
 *   elementos de tipo elemento. Se comprobó que Hanoinr escribe los mismos
 *   15 movimientos que Hanoi para n = 4.
 */
#include <stdio.h>
#include <stdlib.h>

typedef enum Estados {uno, dos} Estados;   /* CORRECCIÓN: typedef */
typedef struct elemento
{
    int n, d, h, u;            /* discos, varilla desde (d), hasta (h) y la que usa (u) */
    Estados estado;            /* uno: antes de la 1.ª llamada; dos: tras ella */
} elemento;
typedef elemento TipoDato;

/* DEPENDENCIA: pila del problema 10.1 con elementos TipoDato */
typedef TipoDato TipoElemento;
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
/* FIN DEPENDENCIA */

void Hanoi(int n, int d, int h, int u)
{
    if (n == 1)
        printf(" llevo disco %3d del palo %3d al palo %3d\n", n, d, h);
    else
    {
        Hanoi(n - 1, d, u, h);
        printf(" llevo disco %3d del palo %3d al palo %3d\n", n, d, h);
        Hanoi(n - 1, u, h, d);
    }
}

void Hanoinr(int n, int d, int h, int u)
{
    elemento e, e1;            /* llamada que se trata y llamada que se apila */
    Pila *p;
    VaciaP(&p);
    e.n = n;
    e.d = d;
    e.h = h;
    e.u = u;
    e.estado = uno;
    AnadeP(&p, e);
    while (!EsVaciaP(p))
    {
        e = PrimeroP(p);
        BorrarP(&p);
        switch (e.estado)
        {
        case uno:
        {
            if (e.n == 1)
                printf(" llevo disco %3d del palo %3d al palo %3d\n", e.n, e.d, e.h);
            else
            {   /* primera llamada recursiva: Hanoi(n - 1, d, u, h) */
                e1.n = e.n - 1;
                e1.estado = uno;
                e1.d = e.d;
                e1.h = e.u;
                e1.u = e.h;
                e.estado = dos;   /* al volver, seguir por el estado dos */
                AnadeP(&p, e);
                AnadeP(&p, e1);
            }
            break;
        }
        case dos:
        {   /* mover el disco n y segunda llamada: Hanoi(n - 1, u, h, d) */
            printf(" llevo disco %3d del palo %3d al palo %3d\n", e.n, e.d, e.h);
            e1.n = e.n - 1;
            e1.estado = uno;
            e1.d = e.u;
            e1.h = e.h;
            e1.u = e.d;
            AnadeP(&p, e1);
        }
        }
    }
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    Hanoinr(4, 1, 2, 3);
    return 0;
}
