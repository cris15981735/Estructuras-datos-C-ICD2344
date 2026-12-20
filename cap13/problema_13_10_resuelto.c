/*
 * Problema 13.10 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 301-302
 *
 * Enunciado:
 *   Escriba un pseudocódigo que efectúe el recorrido en anchura de un árbol
 *   de forma iterativa, visitando los nodos del mismo por niveles.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 302),
 *   que no está disponible. El programa se escribió a partir de
 *   su enunciado: el libro no da análisis,
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (En página Web del libro)
 */

/*
 * Pseudocódigo (RECONSTRUIDA). Se usa una cola de punteros: los nodos
 * salen en el mismo orden en que entran, así que se visitan nivel a nivel,
 * de izquierda a derecha.
 *
 *   procedimiento anchura(E puntero: a)
 *   var cola: c
 *   inicio
 *     si a <> nulo entonces
 *       crear_cola(c)
 *       añadir(c, a)
 *       mientras no esvacia(c) hacer
 *         p <- primero(c)
 *         borrar(c)
 *         visitar(p↑.info)
 *         si p↑.izq <> nulo entonces añadir(c, p↑.izq) fin_si
 *         si p↑.der <> nulo entonces añadir(c, p↑.der) fin_si
 *       fin_mientras
 *     fin_si
 *   fin_procedimiento
 *
 * A continuación, el recorrido en C (con la cola en un array) y un main de
 * prueba.
 */
#include <stdio.h>
#include <stdlib.h>

#define MAXNODOS 100           /* nodos que puede guardar la cola */

typedef struct Nodo
{
    char info;
    struct Nodo *izq, *der;
} Nodo;

void anchura(Nodo *a)
{
    Nodo *cola[MAXNODOS];      /* cola de punteros a nodos */
    int frente = 0, final = 0; /* se saca de frente y se añade en final */
    Nodo *p;
    if (a == NULL)
        return;
    cola[final++] = a;
    while (frente < final)     /* mientras la cola no esté vacía */
    {
        p = cola[frente++];
        printf("%c ", p->info);
        /* cada nodo entra una sola vez, así que basta con MAXNODOS */
        if (p->izq != NULL && final < MAXNODOS)
            cola[final++] = p->izq;
        if (p->der != NULL && final < MAXNODOS)
            cola[final++] = p->der;
    }
    printf("\n");
}

Nodo *nuevo(char c, Nodo *izq, Nodo *der)   /* AÑADIDO: crea un nodo */
{
    Nodo *n = malloc(sizeof(Nodo));
    if (n == NULL)
        exit(1);
    n->info = c;
    n->izq = izq;
    n->der = der;
    return n;
}

void liberar(Nodo *a)
{
    if (a != NULL)
    {
        liberar(a->izq);
        liberar(a->der);
        free(a);
    }
}

/* AÑADIDO: árbol de prueba A(B(D,E),C(-,F(G,-))) */
int main(void)
{
    Nodo *a = nuevo('A', nuevo('B', nuevo('D', NULL, NULL), nuevo('E', NULL, NULL)),
                    nuevo('C', NULL, nuevo('F', nuevo('G', NULL, NULL), NULL)));
    printf("Por niveles: ");
    anchura(a);
    liberar(a);
    return 0;
}
