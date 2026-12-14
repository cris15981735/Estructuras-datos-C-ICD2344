/*
 * Problema 9.1 (resuelto) - Capítulo 9, "Problemas básicos"
 * Páginas 199-201
 *
 * Enunciado:
 *   Escribir una función que reciba como parámetro un puntero a una Lista
 *   Doblemente Enlazada un valor almacenado en él, y elimine la primera
 *   aparición de ese elemento en la lista Doble y otra que que elimine la
 *   primera aparición de un dato en una Lista Doblemente Enlazada y ordenada
 *   crecientemente.
 *
 * Análisis (libro): se busca la primera aparición con un while y una
 * variable lógica Encontrado; en la lista ordenada se puede salir antes
 * cuando ya no puede estar. Luego se borra según el nodo esté al comienzo
 * (mover *Ld y, si hace falta, Ptr->Sig->Ant), en el centro (mover
 * Ptr->Ant->Sig y Ptr->Sig->Ant) o al final, y se libera la memoria.
 *
 * Correcciones:
 *   - El comentario "/ * búsqueda/" no se cierra (falta "*" antes de "/"):
 *     se "come" el bucle de búsqueda hasta el siguiente cierre de
 *     comentario. Se cierra correctamente.
 * OBSERVACIÓN: el tipo RegLD (cabecera y final) se declara pero no se usa.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef char Telemento;        /* tipo de los datos */
struct listaD
{
    Telemento el;              /* dato */
    struct listaD *Ant, *Sig;  /* nodo anterior y siguiente */
};
typedef struct listaD ListaD;
typedef struct
{
    ListaD *Cabecera, *Final;
} RegLD;

/* Elimina la primera aparición de el en una lista doble cualquiera */
void EliminaLD(ListaD **Ld, Telemento el)
{
    ListaD *Ptr;            /* recorre la lista */
    int Encontrado = 0;
    Ptr = *Ld;              /* búsqueda (CORRECCIÓN: comentario cerrado) */
    while ((Ptr != NULL) && (!Encontrado))
    {
        Encontrado = (Ptr->el == el);
        if (!Encontrado)
            Ptr = Ptr->Sig;
    }
    if (Ptr != NULL)
    {
        if (Ptr == *Ld)                 /* comienzo */
        {
            *Ld = Ptr->Sig;
            if (Ptr->Sig != NULL)
                Ptr->Sig->Ant = NULL;
        }
        else if (Ptr->Sig != NULL)      /* centro */
        {
            Ptr->Ant->Sig = Ptr->Sig;
            Ptr->Sig->Ant = Ptr->Ant;
        }
        else
        {
            Ptr->Ant->Sig = NULL;       /* final */
        }
        free(Ptr);
    }
}

/* Elimina la primera aparición de el en una lista doble ordenada */
void BorrarEnOrdenLD(ListaD **Ld, Telemento el)
{
    ListaD *Ant, *Ptr;      /* anterior y actual */
    int Encontrado = 0;     /* 1 al llegar a un dato >= el */
    Ant = NULL;
    Ptr = *Ld;
    while ((!Encontrado) && (Ptr != NULL))
    {
        Encontrado = (el <= (Ptr->el));
        if (!Encontrado)
        {
            Ant = Ptr;
            Ptr = Ptr->Sig;
        }
    }
    if (Encontrado)
        Encontrado = ((Ptr->el) == el);   /* ¿es el dato o uno mayor? */
    if (Encontrado)
    {
        if (Ant == NULL)                  /* principio de lista */
        {
            if (Ptr->Sig == NULL)         /* comienzo y final */
                *Ld = NULL;
            else                          /* comienzo y no final */
            {
                Ptr->Sig->Ant = NULL;
                *Ld = Ptr->Sig;
            }
        }
        else                              /* no comienzo */
        {
            if (Ptr->Sig == NULL)         /* no comienzo y final */
                Ant->Sig = NULL;
            else                          /* Centro */
            {
                Ant->Sig = Ptr->Sig;
                Ptr->Sig->Ant = Ant;
            }
        }
        free(Ptr);
    }
}

/* AÑADIDO: crea una lista doble con los caracteres de s, en orden */
static ListaD *Crear(const char *s)
{
    ListaD *L = NULL, *u = NULL, *p;   /* lista, último nodo y nuevo */
    for (; *s; s++)
    {
        p = (ListaD *)malloc(sizeof(ListaD));
        p->el = *s;
        p->Sig = NULL;
        p->Ant = u;
        if (u == NULL)
            L = p;
        else
            u->Sig = p;
        u = p;
    }
    return L;
}

/* AÑADIDO: escribe la lista hacia delante y hacia atrás (comprueba Ant) */
static void Mostrar(ListaD *L)
{
    ListaD *u = NULL;
    for (; L != NULL; L = L->Sig)
    {
        putchar(L->el);
        u = L;
    }
    printf(" / ");
    for (; u != NULL; u = u->Ant)
        putchar(u->el);
    printf("\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    ListaD *L = Crear("estructura");
    EliminaLD(&L, 'e');   /* comienzo */
    EliminaLD(&L, 'u');   /* centro */
    EliminaLD(&L, 'a');   /* final */
    EliminaLD(&L, 'z');   /* no está */
    Mostrar(L);           /* strctur / rutcrts */
    L = Crear("abcdeg");
    BorrarEnOrdenLD(&L, 'a');
    BorrarEnOrdenLD(&L, 'd');
    BorrarEnOrdenLD(&L, 'g');
    BorrarEnOrdenLD(&L, 'f');   /* no está */
    Mostrar(L);           /* bce / ecb */
    return 0;
}
