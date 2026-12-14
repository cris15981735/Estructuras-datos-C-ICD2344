/*
 * Problema 9.2 (resuelto) - Capítulo 9, "Problemas básicos"
 * Páginas 201-203
 *
 * Enunciado:
 *   Escribir funciones para añadir y borrar datos en una lista doblemente
 *   enlazada ordenada de nombres con nodo cabecera y final.
 *
 * Análisis (libro): lista ordenada con nodo cabecera y nodo final
 * ficticios, con un valor muy pequeño (mini) y uno muy grande (maxi), así
 * todas las inserciones y borrados son "en el centro". El interruptor
 * por_delante decide si la búsqueda empieza por la izquierda o por la
 * derecha.
 *   - Esvacialista: vacía si solo están la cabecera y el final.
 *   - CreaListaVacia: crea los dos nodos ficticios.
 *   - Anade: inserta un nombre en orden.
 *   - sacar: elimina un nombre si está y lo devuelve con un "*" delante.
 *
 * CAMBIO: "void main" pasa a "int main" con return 0.
 * AÑADIDO: el main del libro está incompleto (termina en "…………") y
 *   solo da valor a mini (">", menor que cualquier letra). Se supone
 *   maxi = "~" (mayor que cualquier letra ASCII) y se completa con una
 *   prueba.
 * OBSERVACIÓN: el main del libro hace strcpy(mini, "\0") y luego
 *   strcpy(mini, ">"); probablemente la primera línea iba para maxi. Se
 *   conserva.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define mx 50                  /* longitud máxima de un nombre */

char maxi[mx], mini[mx];       /* valores de los nodos final y cabecera */
struct pointer
{
    char Nombre[mx];           /* dato */
    struct pointer *Sig, *Ant; /* siguiente y anterior */
};
typedef struct pointer puntero;

int Esvacialista(puntero *comienzo)
{
    puntero *pa;               /* nodo que sigue a la cabecera */
    pa = comienzo->Sig;
    if (strcmp(pa->Nombre, maxi) == 0)   /* sólo tiene dos nodos */
        return 1;
    else
        return 0;
}

void CreaListaVacia(puntero **comienzo, puntero **final)
{
    puntero *pa, *lista;       /* nodo final y nodo cabecera */
    pa = (puntero *)malloc(sizeof(puntero));      /* Nodo final */
    strcpy(pa->Nombre, maxi);
    pa->Sig = NULL;
    lista = (puntero *)malloc(sizeof(puntero));   /* Nodo cabecera */
    strcpy(lista->Nombre, mini);
    lista->Sig = pa;
    lista->Ant = NULL;
    pa->Ant = lista;
    *comienzo = lista;
    *final = pa;
}

void Anade(puntero *comienzo, puntero *final, char Nombre[mx], int por_delante)
{
    puntero *pa, *Ant, *pa1;   /* nodo nuevo, nodo ya pasado y nodo actual */
    pa = (puntero *)malloc(sizeof(puntero));      /* Nodo a insertar */
    strcpy(pa->Nombre, Nombre);
    if (por_delante)
    {   /* búsqueda por delante: se para en el primero >= Nombre */
        pa1 = comienzo;
        while (strcmp(pa1->Nombre, Nombre) < 0)
        {
            Ant = pa1;
            pa1 = pa1->Sig;
        }
        /* inserción entre Ant y pa1 */
        Ant->Sig = pa;
        pa->Sig = pa1;
        pa->Ant = Ant;
        pa1->Ant = pa;
    }
    else
    {   /* búsqueda por detrás: se para en el primero <= Nombre */
        pa1 = final;
        while (strcmp(pa1->Nombre, Nombre) > 0)
        {
            Ant = pa1;
            pa1 = pa1->Ant;
        }
        /* inserción entre pa1 y Ant */
        Ant->Ant = pa;
        pa->Sig = Ant;
        pa->Ant = pa1;
        pa1->Sig = pa;
    }
}

void sacar(puntero *comienzo, puntero *final, char Nombre[mx], int por_delante)
{
    puntero *pa, *Ant;         /* nodo actual y nodo ya pasado */
    if (por_delante)
    {
        pa = comienzo;
        while ((strcmp(pa->Nombre, Nombre) < 0) && (pa->Sig != NULL))
        {
            Ant = pa;
            pa = pa->Sig;
        }
        if (strcmp(pa->Nombre, Nombre) == 0)
        {   /* Borrado del nodo */
            strcpy(Nombre, "*");
            strcat(Nombre, pa->Nombre);
            Ant->Sig = pa->Sig;
            pa->Sig->Ant = pa->Ant;
            free(pa);
        }
    }
    else
    {
        pa = final;
        while ((strcmp(pa->Nombre, Nombre) > 0) && (pa->Ant != NULL))
        {
            Ant = pa;
            pa = pa->Ant;
        }
        if (strcmp(pa->Nombre, Nombre) == 0)
        {   /* Borrado del nodo */
            strcpy(Nombre, "*");
            strcat(Nombre, pa->Nombre);
            Ant->Ant = pa->Ant;
            pa->Ant->Sig = pa->Sig;
            free(pa);
        }
    }
}

/* AÑADIDO: escribe la lista sin los nodos ficticios, en los dos sentidos */
static void Mostrar(puntero *comienzo, puntero *final)
{
    puntero *p;
    for (p = comienzo->Sig; p != final; p = p->Sig)
        printf("%s ", p->Nombre);
    printf("/ ");
    for (p = final->Ant; p != comienzo; p = p->Ant)
        printf("%s ", p->Nombre);
    printf("\n");
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    puntero *comienzo, *final;   /* nodos cabecera y final */
    char nom[mx];                /* nombre que se añade o se saca (vuelve con '*') */
    const char *nombres[] = {"Luis", "Ana", "Pedro", "Carmen", "Zoe"};
    int i;
    strcpy(mini, "\0");
    strcpy(mini, ">");
    strcpy(maxi, "~");           /* AÑADIDO: valor supuesto */
    /* AÑADIDO: resto del main (el libro pone "…………") */
    CreaListaVacia(&comienzo, &final);
    printf("vacía: %d\n", Esvacialista(comienzo));
    for (i = 0; i < 5; i++)      /* alterna búsqueda por delante y por detrás */
    {
        strcpy(nom, nombres[i]);
        Anade(comienzo, final, nom, i % 2 == 0);
    }
    Mostrar(comienzo, final);
    strcpy(nom, "Carmen");
    sacar(comienzo, final, nom, 1);
    printf("sacado: %s\n", nom);
    strcpy(nom, "Pedro");
    sacar(comienzo, final, nom, 0);
    printf("sacado: %s\n", nom);
    strcpy(nom, "Juan");
    sacar(comienzo, final, nom, 1);
    printf("no está: %s\n", nom);
    Mostrar(comienzo, final);
    printf("vacía: %d\n", Esvacialista(comienzo));
    return 0;
}
