/*
 * Problema 11.3 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 251-253
 *
 * Enunciado:
 *   Escribir las declaraciones necesarias y las primitivas de gestión de
 *   una cola implementada con una lista circular.
 *
 * Análisis (libro): una Cola es un puntero a un nodo de la lista circular.
 * Si la cola no está vacía, C apunta al último elemento y C->sig al
 * primero. Las primitivas tienen la misma estructura que en el 11.2. El
 * libro solo da el typedef de Cola y las primitivas ("....." en lugar del
 * resto de declaraciones, que son las del 11.2).
 *
 * Correcciones:
 *   - AnadeC con la cola vacía hace "a->sig = (*C);", es decir NULL: el
 *     único nodo no apunta a sí mismo y PrimeroC (C->sig->e) se cae. Debe
 *     ser a->sig = a.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones del 11.2 que el libro omite con "....." */
typedef int TipoElemento;
typedef struct nodoCola
{
    TipoElemento e;            /* dato */
    struct nodoCola *sig;      /* siguiente; el último apunta al primero */
} NodoCola;
/* FIN DEPENDENCIA */

typedef NodoCola *Cola;        /* apunta al último; su siguiente es el primero */

void VaciaC(Cola *C)
{
    *C = NULL;
}

int EsVaciaC(Cola C)
{
    return (C == NULL);
}

void AnadeC(Cola *C, TipoElemento e)
{
    NodoCola *a;               /* nodo nuevo, pasa a ser el último */
    a = (NodoCola *)malloc(sizeof(NodoCola));
    a->e = e;
    if (!EsVaciaC(*C))
    {   /* entre el último y el primero */
        a->sig = (*C)->sig;
        (*C)->sig = a;
    }
    else
        a->sig = a;            /* CORRECCIÓN: el libro pone a->sig = (*C) (NULL) */
    *C = a;
}

void BorrarC(Cola *C)
{
    NodoCola *a;               /* primer nodo, el que se borra */
    if (!EsVaciaC(*C))
    {
        a = (*C)->sig;
        if (a == *C)           /* era el único */
            (*C) = NULL;
        else
            (*C)->sig = a->sig;
        free(a);
    }
    else
    {
        puts("Error eliminacion de una cola vacía");
        exit(-1);
    }
}

TipoElemento PrimeroC(Cola C)
{
    if (EsVaciaC(C))
    {
        puts("Error: cola vacía");
        exit(-1);
    }
    return (C->sig->e);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Cola C;
    int i;
    VaciaC(&C);
    AnadeC(&C, 5);
    printf("primero con un solo dato: %d\n", PrimeroC(C));
    for (i = 1; i <= 4; i++)
        AnadeC(&C, i * 10);    /* 5 10 20 30 40 */
    BorrarC(&C);               /* sale el 5 */
    while (!EsVaciaC(C))       /* 10 20 30 40 */
    {
        printf("%d ", PrimeroC(C));
        BorrarC(&C);
    }
    printf("\n");
    return 0;
}
