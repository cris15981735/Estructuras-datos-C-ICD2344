/*
 * Problema 11.9 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 260-263
 *
 * Enunciado:
 *   Escribir un programa que implemente una cola de prioridad mediante una
 *   lista enlazada ordenada y permita la introducción de datos
 *   interactivamente.
 *
 * Análisis (libro): cada trabajo tiene un nombre (hasta 20 caracteres) y
 * una prioridad entera cualquiera; los de igual prioridad se atienden en
 * orden FIFO. Las primitivas son las del 11.8. AnadeCpR inserta
 * recursivamente y AnadeCp iterativamente; Escribir presenta la cola;
 * NuevoNodoCp crea un nodo. El main introduce trabajos y permite borrarlos.
 *
 * Correcciones:
 *   - NuevoNodoCp se usa antes de declararse (en C11 no hay declaración
 *     implícita): se añade su prototipo.
 *   - scanf("%s", &trabajo.NombreT) pasa la dirección del array (tipo
 *     char (*)[20]); se pasa trabajo.NombreT.
 * CAMBIO: "void main()" pasa a "int main(void)"; "%s" pasa a "%19s" para
 *   no desbordar NombreT; si scanf no puede leer, se toma -1 (fin).
 * OBSERVACIÓN: la versión iterativa AnadeCp no respeta el orden FIFO entre
 *   trabajos de igual prioridad (inserta el nuevo delante de los iguales,
 *   salvo si el igual es el primero). El main usa AnadeCpR, que sí lo
 *   respeta. Se conserva.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int prioridad;             /* menor número = se atiende antes */
    char NombreT[20];          /* nombre del trabajo */
} Trabajo;
typedef struct RegistroCP
{
    Trabajo trabajo;           /* dato */
    struct RegistroCP *sig;    /* siguiente en la cola */
} NodoCp;
typedef NodoCp *ColaPrioridad; /* lista ordenada por prioridad */

NodoCp *NuevoNodoCp(Trabajo trabajo);   /* CORRECCIÓN: prototipo */

void VaciaCp(ColaPrioridad *Cp)
{
    *Cp = NULL;
}

int EsvaciaCp(ColaPrioridad Cp)
{
    return (Cp == NULL);
}

Trabajo PrimeroCp(ColaPrioridad Cp)
{
    if (EsvaciaCp(Cp))
    {
        printf(" cola de prioridad vacia");
        exit(1);
    }
    return (Cp->trabajo);
}

void BorrarCp(ColaPrioridad *Cp)
{
    NodoCp *ab;                /* nodo que se borra (el primero) */
    if (EsvaciaCp(*Cp))
    {
        printf(" cola de priroridad vacia");
        exit(1);
    }
    ab = *Cp;
    *Cp = ab->sig;
    free(ab);
}

/* Inserta recursivamente: delante del primero con prioridad mayor */
void AnadeCpR(ColaPrioridad *Cp, Trabajo trabajo)
{
    NodoCp *nuevonodo;
    if (*Cp == NULL)
    {
        nuevonodo = NuevoNodoCp(trabajo);
        *Cp = nuevonodo;
    }
    else if (trabajo.prioridad < (*Cp)->trabajo.prioridad)
    {
        nuevonodo = NuevoNodoCp(trabajo);
        nuevonodo->sig = *Cp;
        *Cp = nuevonodo;
    }
    else
        AnadeCpR(&((*Cp)->sig), trabajo);   /* sigue en el resto de la lista */
}

void AnadeCp(ColaPrioridad *Cp, Trabajo trabajo)
{
    NodoCp *nuevonodo, *ant, *p;   /* nodo nuevo, anterior y actual */
    nuevonodo = NuevoNodoCp(trabajo);
    if (*Cp == NULL)
        *Cp = nuevonodo;
    else if (trabajo.prioridad < (*Cp)->trabajo.prioridad)
    {
        nuevonodo->sig = *Cp;
        *Cp = nuevonodo;
    }
    else
    {
        ant = p = *Cp;         /* se sabe que no es el primero */
        while ((trabajo.prioridad > p->trabajo.prioridad) && (p->sig != NULL))
        {
            ant = p;
            p = p->sig;
        }
        if (trabajo.prioridad > p->trabajo.prioridad)   /* falta por comprobar el ultimo */
            ant = p;
        nuevonodo->sig = ant->sig;
        ant->sig = nuevonodo;
    }
}

NodoCp *NuevoNodoCp(Trabajo trabajo)
{
    NodoCp *nuevonodo;
    nuevonodo = (NodoCp *)malloc(sizeof(NodoCp));
    nuevonodo->sig = NULL;
    nuevonodo->trabajo = trabajo;
    return nuevonodo;
}

void Escribir(ColaPrioridad Cp)
{
    printf("\n\t\t Cola de prioridad \n");
    for (; Cp; Cp = Cp->sig)
        printf(" %s   %d \n", Cp->trabajo.NombreT, Cp->trabajo.prioridad);
    printf("\n\n");
}

int main(void)   /* CAMBIO: el libro pone void main() */
{
    Trabajo trabajo;
    int d;                     /* -1 termina el borrado */
    ColaPrioridad Cp;
    Cp = NULL;
    do
    {
        printf(" Introduzca prioridad del trabajo   -1 = fin\n");
        if (scanf("%d", &trabajo.prioridad) != 1)   /* CAMBIO */
            trabajo.prioridad = -1;
        if (trabajo.prioridad != -1)
        {
            puts(" nombre del trabajo ");
            if (scanf("%19s", trabajo.NombreT) != 1)   /* CORRECCIÓN: sin &; CAMBIO: %19s */
                trabajo.NombreT[0] = '\0';
            AnadeCpR(&Cp, trabajo);
        }
    } while (trabajo.prioridad != -1);
    Escribir(Cp);
    do
    {
        printf(" borrar -1 = fin\n");
        if (scanf("%d", &d) != 1)   /* CAMBIO */
            d = -1;
        if (d != -1)
            BorrarCp(&Cp);
        Escribir(Cp);
    } while (d != -1);
    return 0;
}
