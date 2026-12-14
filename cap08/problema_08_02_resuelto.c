/*
 * Problema 8.2 (resuelto) - Capítulo 8, "Problemas básicos"
 * Páginas 178-179
 *
 * Enunciado:
 *   Implementar el TAD lista ordenada.
 *
 * Análisis (libro): se usan las declaraciones del ejercicio 8.1 y:
 *   - NuevoNodo: crea un nodo con el dato y Sig a NULL.
 *   - InsertarOrd: inserta el dato dejando la lista ordenada. Si va
 *     primero lo inserta al principio; si no, recorre la lista con un
 *     while hasta encontrar dónde colocarlo.
 *   - BorrarOrd: busca la primera aparición del dato guardando Pos y Ant
 *     (anterior) y lo borra, sea o no el primero de la lista.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones del TAD Lista del problema 8.1 */
typedef int Telemento;
typedef struct Registro
{
    Telemento e;              /* dato del nodo */
    struct Registro *Sig;     /* siguiente nodo */
} Nodo;
/* FIN DEPENDENCIA */

Nodo *NuevoNodo(Telemento e)
{
    Nodo *nn;   /* nodo nuevo */
    nn = (Nodo *)malloc(sizeof(Nodo));
    nn->e = e;
    nn->Sig = NULL;
    return nn;
}

void InsertarOrd(Nodo **L, Telemento e)
{
    Nodo *Nuevo, *Ant, *Pos;   /* nodo nuevo, anterior y actual del recorrido */
    Nuevo = NuevoNodo(e);
    if (*L == NULL)            /* lista vacía */
        *L = Nuevo;
    else if (e <= (*L)->e)     /* va delante del primero */
    {
        Nuevo->Sig = *L;
        *L = Nuevo;
    }
    else
    {   /* la insercion se realiza no en la primera poscicion de la lista */
        Ant = Pos = *L;
        while ((e > Pos->e) && (Pos->Sig != NULL))
        {
            Ant = Pos;
            Pos = Pos->Sig;
        }
        if (e > Pos->e)        /* falta por comprobar el ultimo */
            Ant = Pos;
        Nuevo->Sig = Ant->Sig;
        Ant->Sig = Nuevo;
    }
}

void BorrarOrd(Nodo **L, Telemento e)
{
    Nodo *Ant, *Pos;     /* anterior y actual del recorrido */
    int Encontrado = 0;  /* 1 cuando se llega a un nodo con dato >= e */
    Ant = NULL;
    Pos = *L;
    while ((!Encontrado) && (Pos != NULL))
    {
        Encontrado = (e <= (Pos->e));
        if (!Encontrado)
        {
            Ant = Pos;
            Pos = Pos->Sig;
        }
    }
    if (Encontrado)      /* se corto la busqueda hay que ver si esta en lista */
        Encontrado = ((Pos->e) == e);
    if (Encontrado)      /* si es verdadero hay que borrar */
    {
        if (Ant == NULL) /* se borra en la primera posicion */
            *L = Pos->Sig;
        else             /* borrado en centro o final de lista */
            Ant->Sig = Pos->Sig;
        free(Pos);
    }
}

/* AÑADIDO: escribe la lista */
static void Mostrar(Nodo *L)
{
    for (; L != NULL; L = L->Sig)
        printf("%d ", L->e);
    printf("\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Nodo *L = NULL;   /* lista ordenada, empieza vacía */
    int datos[] = {5, 2, 8, 2, 9, 1, 5};   /* datos de prueba */
    int i;
    for (i = 0; i < 7; i++)
        InsertarOrd(&L, datos[i]);
    Mostrar(L);              /* 1 2 2 5 5 8 9 */
    BorrarOrd(&L, 1);        /* primero */
    BorrarOrd(&L, 5);        /* una aparición */
    BorrarOrd(&L, 9);        /* último */
    BorrarOrd(&L, 7);        /* no está */
    Mostrar(L);              /* 2 2 5 8 */
    return 0;
}
