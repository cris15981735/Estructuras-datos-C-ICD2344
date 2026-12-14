/*
 * Problema 13.13 (resuelto) - Capítulo 13, "Problemas avanzados"
 * Páginas 303-306
 *
 * Enunciado:
 *   Implementar las funciones necesarias para manipular un árbol binario de
 *   búsqueda cuyos nodos almacenan números enteros. Implementar todos ellos
 *   de forma recursiva.
 *
 * Análisis (libro): funciones básicas inicializar, vacio, insertar,
 * buscar, borrar, eliminar un nodo y recorrer el árbol. Auxiliares:
 * construir (crea el nodo nuevo en la inserción) y menor (busca la menor
 * clave de un subárbol; la usa eliminar cuando el nodo tiene dos ramas no
 * vacías: se copia en él la menor clave de su subárbol derecho y se borra
 * esa clave de ese subárbol).
 *
 * CAMBIO: se quita el ';' tras la llave de inicializar (-pedantic); se
 *   añaden llaves en borrar (mismo significado; evitan el aviso de "else"
 *   ambiguo); "int main()" pasa a "int main(void)".
 * OBSERVACIÓN: en scanf("%d*c ", &nm) el "*c" probablemente quería ser
 *   "%*c"; tal como está, scanf no encuentra el '*' literal y termina
 *   tras el número, así que funciona. Se conserva.
 * AÑADIDO: se comprueba lo que devuelve scanf (fin de entrada = 0).
 */

/* Arbol binario de busqueda. Implementación recursiva */

#include <stdio.h>
#include <stdlib.h>
#define True 1
#define False 0

typedef struct Arbol
{
    int info;                  /* clave */
    struct Arbol *izq;         /* claves menores */
    struct Arbol *der;         /* claves mayores */
} arbol;

void inicializar(arbol **a);
int vacio(arbol *a);
void insertar(arbol **a, int e);
void borrar(arbol **a, int c);
void buscar(arbol *a, int c, int *encontrado);
void recorreras(arbol *a);
void recorrerdes(arbol *a);
arbol *construir(arbol *a, int e, arbol *b);
void menor(arbol *a, int *e);
void eliminar(arbol **a);

void inicializar(arbol **a)
{
    *a = NULL;
}                              /* CAMBIO: sin ';' */

int vacio(arbol *a)
{
    return a == NULL;
}

void buscar(arbol *a, int c, int *encontrado)
{
    if (vacio(a))
        *encontrado = False;
    else if (a->info == c)
        *encontrado = True;
    else if (a->info > c)
        buscar(a->izq, c, encontrado);   /* menor: a la izquierda */
    else
        buscar(a->der, c, encontrado);
}

/* Crea un nodo con clave e y subárboles a (izquierdo) y b (derecho) */
arbol *construir(arbol *a, int e, arbol *b)
{
    arbol *nuevo;
    nuevo = (arbol *)malloc(sizeof(arbol));
    nuevo->info = e;
    nuevo->izq = a;
    nuevo->der = b;
    return nuevo;
}

/* Inserta e si no está (las claves repetidas se ignoran) */
void insertar(arbol **a, int e)
{
    if (vacio(*a))
        *a = construir(NULL, e, NULL);
    else if ((*a)->info > e)
        insertar(&(*a)->izq, e);
    else if ((*a)->info < e)
        insertar(&(*a)->der, e);
}

/* Menor clave del árbol a (el nodo más a la izquierda) */
void menor(arbol *a, int *e)
{
    if (a->izq == NULL)
        *e = a->info;
    else
        menor(a->izq, e);
}

/* Elimina el nodo *a */
void eliminar(arbol **a)
{
    arbol *auxi;               /* nodo que se libera */
    int e;                     /* menor clave del subárbol derecho */
    if ((*a)->izq == NULL)     /* sin hijo izquierdo: sube el derecho */
    {
        auxi = *a;
        *a = (*a)->der;
        free(auxi);
    }
    else if ((*a)->der == NULL)   /* sin hijo derecho: sube el izquierdo */
    {
        auxi = *a;
        *a = (*a)->izq;
        free(auxi);
    }
    else                       /* dos hijos */
    {
        menor((*a)->der, &e);
        (*a)->info = e;
        borrar(&(*a)->der, e);
    }
}

void borrar(arbol **a, int c)
{
    if (*a != NULL)
    {                          /* CAMBIO: llaves */
        if ((*a)->info == c)
            eliminar(a);
        else if ((*a)->info > c)
            borrar(&(*a)->izq, c);
        else
            borrar(&(*a)->der, c);
    }
}

/* Recorrido inorden: claves en orden ascendente */
void recorreras(arbol *a)
{
    if (!vacio(a))
    {
        recorreras(a->izq);
        printf(" %d ", a->info);
        recorreras(a->der);
    }
}

/* Inorden empezando por la derecha: orden descendente */
void recorrerdes(arbol *a)
{
    if (!vacio(a))
    {
        recorrerdes(a->der);
        printf(" %d ", a->info);
        recorrerdes(a->izq);
    }
}

/* función main para probar el buen funcionamiento */

int main(void)   /* CAMBIO: int main() */
{
    int nm;                    /* número leído; 0 termina */
    arbol *a;
    char pausa;
    inicializar(&a);
    printf("Deme numero (0 -> Fin): ");
    if (scanf("%d*c ", &nm) != 1)   /* AÑADIDO: comprobar la lectura */
        nm = 0;
    while (nm != 0)
    {
        insertar(&a, nm);
        printf("Deme numero (0 -> Fin): ");
        if (scanf("%d*c ", &nm) != 1)
            nm = 0;
    }
    recorrerdes(a);
    puts("");
    recorreras(a);
    printf("\n Pulse cualquier tecla para continuar ... ");
    scanf("%c%*c", &pausa);
    return 0;
}
