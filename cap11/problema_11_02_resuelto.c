/*
 * Problema 11.2 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 250-251
 *
 * Enunciado:
 *   Escribir las declaraciones necesarias y las primitivas de gestión de
 *   una cola implementada con listas enlazadas.
 *
 * Análisis (libro): la cola es una estructura con dos punteros a la lista:
 * Frente (primer elemento) y Final (último).
 *   - VaciaC: pone Frente y Final a NULL.
 *   - EsVaciaC: la cola está vacía si Frente vale NULL.
 *   - PrimeroC: devuelve el dato del nodo Frente (la cola no debe estar
 *     vacía).
 *   - AnadeC: crea un nodo que pasa a ser el siguiente de Final (si la
 *     cola está vacía, Frente apunta a él); Final siempre se mueve a él.
 *   - BorrarC: avanza Frente y libera el nodo (la cola no debe estar
 *     vacía).
 *
 * Correcciones:
 *   - "struct nodoCola {...} NodoCola;" declara una variable llamada
 *     NodoCola, no un tipo, y después "NodoCola *Frente" no compila. Se
 *     añade typedef.
 * OBSERVACIÓN: los prototipos se llaman BorraC y EsvaciaC, pero las
 *   funciones definidas son BorrarC y EsVaciaC (C distingue mayúsculas).
 *   Compila porque esos prototipos no se usan; se conservan.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef int TipoElemento;      /* tipo de los datos de la cola */
typedef struct nodoCola
{
    TipoElemento e;            /* dato */
    struct nodoCola *sig;      /* siguiente (hacia el final) */
} NodoCola;                    /* CORRECCIÓN: faltaba typedef */

typedef struct
{
    NodoCola *Frente, *Final;  /* primer y último nodo */
} Cola;

void VaciaC(Cola *C);
void AnadeC(Cola *C, TipoElemento e);
void BorraC(Cola *C);
TipoElemento PrimeroC(Cola C);
int EsvaciaC(Cola C);

void VaciaC(Cola *C)
{
    C->Frente = NULL;
    C->Final = NULL;
}

int EsVaciaC(Cola C)
{
    return (C.Frente == NULL);
}

/* Añade e al final */
void AnadeC(Cola *C, TipoElemento e)
{
    NodoCola *a;               /* nodo nuevo */
    a = (NodoCola *)malloc(sizeof(NodoCola));
    a->e = e;
    a->sig = NULL;
    if (EsVaciaC(*C))
        C->Frente = a;         /* cola vacía: también es el primero */
    else
        C->Final->sig = a;
    C->Final = a;
}

/* Quita el primero */
void BorrarC(Cola *C)
{
    NodoCola *a;               /* nodo que se libera */
    if (!EsVaciaC(*C))
    {
        a = C->Frente;
        C->Frente = C->Frente->sig;
        if (C->Frente == NULL)
            C->Final = NULL;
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
    return (C.Frente->e);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Cola C;
    int i;
    VaciaC(&C);
    for (i = 1; i <= 5; i++)
        AnadeC(&C, i * 10);    /* entran 10 20 30 40 50 */
    BorrarC(&C);               /* sale el 10 */
    AnadeC(&C, 60);
    while (!EsVaciaC(C))       /* 20 30 40 50 60 */
    {
        printf("%d ", PrimeroC(C));
        BorrarC(&C);
    }
    printf("\n");
    return 0;
}
