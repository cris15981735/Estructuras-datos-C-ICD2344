/*
 * Problema 14.12 (resuelto) - Capítulo 14, "Problemas avanzados"
 * Páginas 340-343
 *
 * Enunciado:
 *   Crear un programa con los procedimientos básicos necesarios para la
 *   manipulación de un árbol AVL, a saber: creación del árbol, inserción y
 *   borrado de nodos, así como para efectuar listados ordenados ascendente o
 *   descendentemente por pantalla de la información almacenada en el mismo.
 *   El programa debe mostrar un dibujo del árbol cada vez que se realice la
 *   inserción o el borrado de un elemento.
 *
 * Análisis (libro): corresponde a la teoría. El parámetro sw tiene distinto
 * significado según la operación: en la inserción se activa cuando el
 * subárbol aumenta de altura y en el borrado cuando disminuye. En el
 * borrado hacen falta cuatro rotaciones simples: las dos de la inserción
 * y rotacionii2 (a->Fe = -1 y p->Fe = 0) y rotaciondd2 (a->Fe = 1 y
 * p->Fe = 0), que dejan factores de equilibrio distintos de 0.
 *
 * RECONSTRUIDA: el libro solo imprime las declaraciones y el main; "la
 *   implementación de las funciones se encuentra en la página Web" (página
 *   340). Para que el programa compile y funcione, las funciones se
 *   escriben aquí (AÑADIDO) traduciendo a C los pseudocódigos de los
 *   problemas 14.9 (inserción) y 14.10 (borrado), las funciones
 *   inicializar, vacio, construir, menor, buscar y recorridos del 13.13 y
 *   dibujar del 13.4. No es el código de la web.
 * CAMBIO: "int main()" pasa a "int main(void)"; pausa se marca como usada;
 *   se comprueba lo que devuelve scanf (fin de entrada = 0).
 * OBSERVACIÓN: el main usa scanf("%d*c ", ...) y, en el último,
 *   "%d%*c "; el "*c" sin "%" probablemente quería ser "%*c". Funcionan
 *   igual (scanf no encuentra el '*' y termina). Se conservan.
 * Ejecución del libro: insertar 1..7 y luego borrar; la salida del libro
 *   son figuras (no se transcriben). Con este código, tras insertar 1..7
 *   el árbol es 4(2(1,3),6(5,7)), el mismo árbol perfecto. Además se
 *   comprobó que, insertando las secuencias de los problemas 14.4 y 14.5,
 *   se obtienen los árboles de sus figuras.
 */
#include <stdio.h>
#include <stdlib.h>
#define True 1
#define False 0

typedef struct Arbol
{
    int info;                  /* clave */
    struct Arbol *izq;
    struct Arbol *der;
    int Fe;                    /* factor de equilibrio: altura der - altura izq */
} arbol;

void inicializar(arbol **a);
int vacio(arbol *a);
void insertar(arbol **a, int e, int *sw);
void borrar(arbol **a, int c, int *sw);
void buscar(arbol *a, int c, int *encontrado);
void recorreras(arbol *a);
void recorrerdes(arbol *a);
arbol *construir(arbol *a, int e, arbol *b);
void menor(arbol *a, int *e);
void eliminar(arbol **a, int *sw);
void rotacioniisimple(arbol **a);
void rotacionddsimple(arbol **a);
void rotacioniddoble(arbol **a);
void rotaciondidoble(arbol **a);
void actualizarizq(arbol **a, int *sw);
void actualizarder(arbol **a, int *sw);
void rotacionii2(arbol **a);
void rotaciondd2(arbol **a);
void actualizarbd(arbol **a, int *sw);
void actualizarbi(arbol **a, int *sw);
void dibujar(arbol *a, int h);

/* Programa principal */

int main(void)   /* CAMBIO: int main() */
{
    int nm;                    /* número leído; 0 termina */
    char pausa;
    arbol *a;
    int sw;                    /* indica si el subárbol cambió de altura */
    inicializar(&a);
    printf("Deme numero (0 -> Fin): ");
    if (scanf("%d*c ", &nm) != 1)   /* CAMBIO: comprobar la lectura */
        nm = 0;
    while (nm != 0)
    {
        insertar(&a, nm, &sw);
        dibujar(a, 0);
        puts("");
        printf("Deme numero (0 -> Fin): ");
        if (scanf("%d*c ", &nm) != 1)
            nm = 0;
    }
    printf("Deme numero a borrar(0 -> Fin): ");
    if (scanf("%d*c ", &nm) != 1)
        nm = 0;
    while (nm != 0)
    {
        borrar(&a, nm, &sw);
        dibujar(a, 0);
        puts("");
        printf("Deme numero a borrar(0 -> Fin): ");
        if (scanf("%d%*c ", &nm) != 1)
            nm = 0;
    }
    pausa = getchar();
    (void)pausa;               /* CAMBIO: evita el aviso de variable no usada */
    return 0;
}

/* ---- AÑADIDO: implementación (RECONSTRUIDA, ver cabecera) ---- */

void inicializar(arbol **a)
{
    *a = NULL;
}

int vacio(arbol *a)
{
    return a == NULL;
}

arbol *construir(arbol *a, int e, arbol *b)
{
    arbol *nuevo = (arbol *)malloc(sizeof(arbol));
    nuevo->info = e;
    nuevo->izq = a;
    nuevo->der = b;
    return nuevo;
}

void buscar(arbol *a, int c, int *encontrado)
{
    if (vacio(a))
        *encontrado = False;
    else if (a->info == c)
        *encontrado = True;
    else if (a->info > c)
        buscar(a->izq, c, encontrado);
    else
        buscar(a->der, c, encontrado);
}

void recorreras(arbol *a)      /* inorden: ascendente */
{
    if (!vacio(a))
    {
        recorreras(a->izq);
        printf(" %d ", a->info);
        recorreras(a->der);
    }
}

void recorrerdes(arbol *a)     /* inorden desde la derecha: descendente */
{
    if (!vacio(a))
    {
        recorrerdes(a->der);
        printf(" %d ", a->info);
        recorrerdes(a->izq);
    }
}

void menor(arbol *a, int *e)   /* menor clave: el nodo más a la izquierda */
{
    if (a->izq == NULL)
        *e = a->info;
    else
        menor(a->izq, e);
}

/* Dibuja el árbol tumbado (raíz a la izquierda), como en el 13.4 */
void dibujar(arbol *a, int h)
{
    int i;
    if (a != NULL)
    {
        dibujar(a->der, h + 1);
        for (i = 1; i <= h; i++)
            printf("      ");
        printf("%d\n", a->info);
        dibujar(a->izq, h + 1);
    }
}

/* Inserción (pseudocódigo del 14.9). *sw = 1 si el subárbol ha crecido */
void insertar(arbol **a, int e, int *sw)
{
    if (*a == NULL)
    {
        *a = construir(NULL, e, NULL);
        (*a)->Fe = 0;
        *sw = True;            /* inicialmente se considera que el subárbol ha crecido */
    }
    else if ((*a)->info > e)
    {
        insertar(&(*a)->izq, e, sw);
        if (*sw)
            actualizarizq(a, sw);
    }
    else if ((*a)->info < e)
    {
        insertar(&(*a)->der, e, sw);
        if (*sw)
            actualizarder(a, sw);
    }
    else
        *sw = False;           /* ya estaba */
}

/* La rama izquierda de *a ha crecido */
void actualizarizq(arbol **a, int *sw)
{
    switch ((*a)->Fe)
    {
    case 1:
        (*a)->Fe = 0;
        *sw = False;
        break;
    case 0:
        (*a)->Fe = -1;
        break;
    case -1:                   /* queda en -2: hay que rotar */
        if ((*a)->izq->Fe == -1)
            rotacioniisimple(a);
        else
            rotacioniddoble(a);
        *sw = False;
        break;
    }
}

/* La rama derecha de *a ha crecido */
void actualizarder(arbol **a, int *sw)
{
    switch ((*a)->Fe)
    {
    case -1:
        (*a)->Fe = 0;
        *sw = False;
        break;
    case 0:
        (*a)->Fe = 1;
        break;
    case 1:                    /* queda en 2: hay que rotar */
        if ((*a)->der->Fe == 1)
            rotacionddsimple(a);
        else
            rotaciondidoble(a);
        *sw = False;
        break;
    }
}

void rotacioniisimple(arbol **a)
{
    arbol *p = (*a)->izq;
    (*a)->izq = p->der;
    p->der = *a;
    p->Fe = 0;
    (*a)->Fe = 0;
    *a = p;
}

void rotacionddsimple(arbol **a)
{
    arbol *p = (*a)->der;
    (*a)->der = p->izq;
    p->izq = *a;
    p->Fe = 0;
    (*a)->Fe = 0;
    *a = p;
}

void rotacioniddoble(arbol **a)
{
    arbol *p1 = (*a)->izq, *p2 = p1->der;
    p1->der = p2->izq;
    p2->izq = p1;
    (*a)->izq = p2->der;
    p2->der = *a;
    p1->Fe = (p2->Fe == 1) ? -1 : 0;
    (*a)->Fe = (p2->Fe == -1) ? 1 : 0;
    p2->Fe = 0;
    *a = p2;
}

void rotaciondidoble(arbol **a)
{
    arbol *p1 = (*a)->der, *p2 = p1->izq;
    p1->izq = p2->der;
    p2->der = p1;
    (*a)->der = p2->izq;
    p2->izq = *a;
    (*a)->Fe = (p2->Fe == 1) ? -1 : 0;
    p1->Fe = (p2->Fe == -1) ? 1 : 0;
    p2->Fe = 0;
    *a = p2;
}

/* Borrado (pseudocódigo del 14.10). *sw = 1 si el subárbol ha decrecido */
void borrar(arbol **a, int c, int *sw)
{
    if (*a == NULL)
        *sw = False;           /* no está */
    else if ((*a)->info == c)
        eliminar(a, sw);
    else if ((*a)->info > c)
    {
        borrar(&(*a)->izq, c, sw);
        if (*sw)
            actualizarbi(a, sw);
    }
    else
    {
        borrar(&(*a)->der, c, sw);
        if (*sw)
            actualizarbd(a, sw);
    }
}

void eliminar(arbol **a, int *sw)
{
    arbol *auxi;
    int e;
    if ((*a)->izq == NULL)
    {
        auxi = *a;
        *a = (*a)->der;
        free(auxi);
        *sw = True;            /* el árbol ha decrecido en altura */
    }
    else if ((*a)->der == NULL)
    {
        auxi = *a;
        *a = (*a)->izq;
        free(auxi);
        *sw = True;
    }
    else                       /* dos hijos: se sustituye por el menor de la derecha */
    {
        menor((*a)->der, &e);
        (*a)->info = e;
        borrar(&(*a)->der, e, sw);
        if (*sw)
            actualizarbd(a, sw);
    }
}

/* La rama izquierda de *a ha decrecido */
void actualizarbi(arbol **a, int *sw)
{
    switch ((*a)->Fe)
    {
    case -1:
        (*a)->Fe = 0;
        break;
    case 0:
        (*a)->Fe = 1;
        *sw = False;
        break;
    case 1:
        switch ((*a)->der->Fe)
        {
        case 1:
            rotacionddsimple(a);
            break;
        case -1:
            rotaciondidoble(a);
            break;
        case 0:
            rotaciondd2(a);
            *sw = False;
            break;
        }
        break;
    }
}

/* La rama derecha de *a ha decrecido */
void actualizarbd(arbol **a, int *sw)
{
    switch ((*a)->Fe)
    {
    case 1:
        (*a)->Fe = 0;
        break;
    case 0:
        (*a)->Fe = -1;
        *sw = False;
        break;
    case -1:
        switch ((*a)->izq->Fe)
        {
        case -1:
            rotacioniisimple(a);
            break;
        case 1:
            rotacioniddoble(a);
            break;
        case 0:
            rotacionii2(a);
            *sw = False;
            break;
        }
        break;
    }
}

void rotaciondd2(arbol **a)
{
    arbol *p = (*a)->der;
    (*a)->der = p->izq;
    p->izq = *a;
    p->Fe = -1;
    (*a)->Fe = 1;
    *a = p;
}

void rotacionii2(arbol **a)
{
    arbol *p = (*a)->izq;
    (*a)->izq = p->der;
    p->der = *a;
    p->Fe = 1;
    (*a)->Fe = -1;
    *a = p;
}
