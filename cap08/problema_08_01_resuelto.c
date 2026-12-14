/*
 * Problema 8.1 (resuelto) - Capítulo 8, "Problemas básicos"
 * Páginas 176-178
 *
 * Enunciado:
 *   Efectuar la implementación del TAD Lista .
 *
 * Análisis (libro): siguiendo la especificación del TAD Lista se
 * implementan las primitivas VaciaL (crea la lista vacía), EsVaciaL (decide
 * si está vacía), PrimeroL (devuelve el primer elemento), InsertaPL
 * (inserta como primer elemento), RestoL (puntero al segundo elemento),
 * ModificaL (cambia el primer elemento) y BorraPL (borra el primero).
 *
 * Correcciones:
 *   - PrimeroL hacía "return NULL;" en una función que devuelve Telemento
 *     (int): aviso de conversión de puntero a entero. Se devuelve 0.
 * OBSERVACIÓN: el análisis llama InsertaPL y RestoL a las funciones que el
 *   código llama AnadePL y Resto; se conservan los nombres del código.
 * OBSERVACIÓN: ModificaL comprueba "L == NULL", pero L es la dirección de
 *   la lista y nunca es NULL; lo que habría que comprobar es *L == NULL. Con
 *   una lista vacía el programa se cae. Se conserva (el main no lo hace).
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef int Telemento;   /* tipo de los datos de la lista */
typedef struct Registro
{
    Telemento e;              /* dato del nodo */
    struct Registro *Sig;     /* siguiente nodo, NULL si es el último */
} Nodo;

void VaciaL(Nodo **L)
{
    *L = NULL;
}

int EsVaciaL(Nodo *L)
{
    return (L == NULL);
}

/* Inserta e como primer elemento de la lista */
void AnadePL(Nodo **L, Telemento e)
{
    Nodo *Nuevo;   /* nodo que se crea para e */
    Nuevo = (Nodo *)malloc(sizeof(Nodo));
    Nuevo->e = e;
    Nuevo->Sig = *L;   /* el nuevo apunta al antiguo primero */
    *L = Nuevo;
}

void BorraPL(Nodo **L)
{
    Nodo *Ptr;   /* nodo que se libera */
    Ptr = *L;
    if (Ptr == NULL)
    {
        printf("errror en BorraP");
        return;
    }
    *L = Ptr->Sig;
    free(Ptr);
}

Nodo *Resto(Nodo *L)
{
    if (L == NULL)
    {
        printf("error en restoL \n");
        return NULL;
    }
    return L->Sig;
}

void ModificaL(Nodo **L, Telemento e)
{
    if (L == NULL)   /* OBSERVACIÓN: debería ser *L == NULL */
    {
        printf("error en ModificaL \n");
        return;
    }
    (*L)->e = e;
}

Telemento PrimeroL(Nodo *L)
{
    if (L == NULL)
    {
        printf("error en PrimeroL \n");
        return 0;   /* CORRECCIÓN: el libro pone return NULL */
    }
    return L->e;
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Nodo *L, *p;   /* lista y puntero para recorrerla */
    int i;
    VaciaL(&L);
    printf("vacía: %d\n", EsVaciaL(L));
    for (i = 1; i <= 4; i++)
        AnadePL(&L, i * 10);           /* queda 40 30 20 10 */
    ModificaL(&L, 99);                 /* 99 30 20 10 */
    BorraPL(&L);                       /* 30 20 10 */
    printf("primero: %d, segundo: %d\n", PrimeroL(L), PrimeroL(Resto(L)));
    for (p = L; p != NULL; p = Resto(p))
        printf("%d ", PrimeroL(p));
    printf("\n");
    while (!EsVaciaL(L))
        BorraPL(&L);
    printf("vacía: %d\n", EsVaciaL(L));
    return 0;
}
