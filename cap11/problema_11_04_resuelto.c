/*
 * Problema 11.4 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 253-255
 *
 * Enunciado:
 *   Se define una bicola como una cola de doble entrada. Los elementos
 *   pueden entrar y salir por cada uno de los extremos. Las primitivas son:
 *     VaciaBi     Crea una bicola que está vacía.
 *     EsVaciaBi   Nos dice si una bicola es vacía.
 *     AnadeBiP    Añade a una bicola un elemento por el principio.
 *     AnadeBiF    Añade a una bicola un elemento por el final.
 *     PrimeroBiP  Extrae el primer elemento por el principio de una bicola.
 *     PrimeroBiF  Extrae el primer elemento por el final de una bicola.
 *     BorraBiP    Borra el primer elemento por el principio de una bicola.
 *     BorraBiF    Borra el primer elemento por el final de una bicola.
 *   Definir la sintaxis y la semántica de las funciones de una bicola.
 *   Implementar el TAD anterior mediante listas doblemente enlazadas.
 *
 * Análisis (libro): la sintaxis y la semántica se definen "de la forma
 * habitual (véase el apartado 11.6)"; el libro no las escribe aquí. La
 * implementación usa una lista doble sin nodos cabecera ni final; la
 * bicola es un registro con dos punteros: Frente y Final. En el código,
 * PrimeroBiP/PrimeroBiF se llaman PrimeroBP/PrimeroBF y devuelven el dato
 * por un parámetro.
 *
 * Correcciones:
 *   - "struct Puntero {...} puntero;" declara una variable, no un tipo:
 *     "puntero *Frente" no compila. Se añade typedef.
 *   - BorraBiF pone "(*B).Final->Ant = NULL;" cuando debe cortar el enlace
 *     hacia el nodo borrado: "(*B).Final->Sig = NULL;". Con el código del
 *     libro el nuevo último sigue apuntando al nodo liberado y pierde su
 *     anterior: dos BorraBiF seguidos (con 3 o más datos) dejan Final a
 *     NULL y el programa se cae.
 *   - Se quitan los ';' tras las llaves de cierre de las funciones
 *     (-pedantic).
 * AÑADIDO: main de prueba. (string.h del libro no se usa.)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int Telemento;         /* tipo de los datos */
typedef struct Puntero
{
    Telemento Info;            /* dato */
    struct Puntero *Sig, *Ant; /* siguiente y anterior */
} puntero;                     /* CORRECCIÓN: faltaba typedef */
typedef struct
{
    puntero *Frente, *Final;   /* extremos de la bicola */
} Bicola;

void VaciaBi(Bicola *B);
int EsvaciaBi(Bicola B);
void AnadeBiP(Bicola *B, Telemento e);
void AnadeBiF(Bicola *B, Telemento e);
void PrimeroBP(Bicola B, Telemento *e);
void PrimeroBF(Bicola B, Telemento *e);
void BorraBiP(Bicola *B);
void BorraBiF(Bicola *B);

void VaciaBi(Bicola *B)
{
    (*B).Frente = NULL;
    (*B).Final = NULL;
}

int EsvaciaBi(Bicola B)
{
    return B.Frente == NULL;
}

void AnadeBiP(Bicola *B, Telemento e)
{
    puntero *aux;              /* nodo nuevo, delante del Frente */
    aux = (puntero *)malloc(sizeof(puntero));
    aux->Info = e;
    aux->Ant = NULL;
    aux->Sig = (*B).Frente;
    if ((*B).Frente == NULL)
        (*B).Final = aux;
    else
        (*B).Frente->Ant = aux;
    (*B).Frente = aux;
}

void AnadeBiF(Bicola *B, Telemento e)
{
    puntero *aux;              /* nodo nuevo, detrás del Final */
    aux = (puntero *)malloc(sizeof(puntero));
    aux->Info = e;
    aux->Sig = NULL;
    aux->Ant = (*B).Final;
    if ((*B).Final == NULL)
        (*B).Frente = aux;
    else
        (*B).Final->Sig = aux;
    (*B).Final = aux;
}

void PrimeroBP(Bicola B, Telemento *e)
{
    if (B.Frente != NULL)
        *e = B.Frente->Info;
}

void PrimeroBF(Bicola B, Telemento *e)
{
    if (B.Final != NULL)
        *e = B.Final->Info;
}

void BorraBiP(Bicola *B)
{
    puntero *aux;              /* nodo que se borra */
    if ((*B).Frente != NULL)
    {
        aux = (*B).Frente;
        if ((*B).Frente == (*B).Final)   /* solo había uno */
        {
            (*B).Frente = NULL;
            (*B).Final = NULL;
        }
        else
        {
            (*B).Frente = aux->Sig;
            (*B).Frente->Ant = NULL;
        }
        aux->Sig = NULL;
        free(aux);
    }
}

void BorraBiF(Bicola *B)
{
    puntero *aux;              /* nodo que se borra */
    if ((*B).Final != NULL)
    {
        aux = (*B).Final;
        if ((*B).Frente == (*B).Final)
        {
            (*B).Frente = NULL;
            (*B).Final = NULL;
        }
        else
        {
            (*B).Final = aux->Ant;
            (*B).Final->Sig = NULL;   /* CORRECCIÓN: el libro pone ->Ant */
        }
        aux->Ant = NULL;
        free(aux);
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Bicola B;
    Telemento e;
    VaciaBi(&B);
    AnadeBiF(&B, 2);
    AnadeBiF(&B, 3);
    AnadeBiP(&B, 1);
    AnadeBiF(&B, 4);           /* 1 2 3 4 */
    BorraBiF(&B);              /* 1 2 3 */
    AnadeBiP(&B, 0);           /* 0 1 2 3 */
    PrimeroBP(B, &e);
    printf("principio %d, ", e);
    PrimeroBF(B, &e);
    printf("final %d\n", e);
    while (!EsvaciaBi(B))      /* saca todo por el principio: 0 1 2 3 */
    {
        PrimeroBP(B, &e);
        printf("%d ", e);
        BorraBiP(&B);
    }
    printf("\n");
    return 0;
}
