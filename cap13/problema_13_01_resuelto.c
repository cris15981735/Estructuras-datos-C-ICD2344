/*
 * Problema 13.1 (resuelto) - Capítulo 13, "Problemas básicos"
 * Página 295
 *
 * Enunciado:
 *   Escribir los pseudocódigos para efectuar de manera recursiva el recorrido
 *   de un árbol de las siguientes tres formas: Preorden (visitar la raíz,
 *   recorrer en preorden el subárbol izquierdo, recorrer en preorden el
 *   subárbol derecho), Inorden (recorrer inorden el subárbol izquierdo, visitar
 *   la raíz, recorrer inorden el subárbol derecho), Postorden (recorrer en
 *   postorden el subárbol izquierdo, recorrer en postorden el subárbol derecho,
 *   visitar la raíz).
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 295),
 *   que no está disponible. El programa se escribió a partir de
 *   su enunciado: el libro no da análisis,
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * (Solución en la página Web del libro)
 */

/*
 * Pseudocódigos (RECONSTRUIDA):
 *
 *   procedimiento preorden(E puntero: a)
 *   inicio
 *     si a <> nulo entonces
 *       visitar(a↑.info)
 *       preorden(a↑.izq)
 *       preorden(a↑.der)
 *     fin_si
 *   fin_procedimiento
 *
 *   procedimiento inorden(E puntero: a)
 *   inicio
 *     si a <> nulo entonces
 *       inorden(a↑.izq)
 *       visitar(a↑.info)
 *       inorden(a↑.der)
 *     fin_si
 *   fin_procedimiento
 *
 *   procedimiento postorden(E puntero: a)
 *   inicio
 *     si a <> nulo entonces
 *       postorden(a↑.izq)
 *       postorden(a↑.der)
 *       visitar(a↑.info)
 *     fin_si
 *   fin_procedimiento
 *
 * El caso base de la recursión es el árbol vacío (a = nulo): no hace nada.
 * A continuación, los tres recorridos en C y un main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo
{
    char info;
    struct Nodo *izq, *der;    /* subárboles izquierdo y derecho */
} Nodo;

void visitar(char c) { printf("%c ", c); }

void preorden(Nodo *a)
{
    if (a != NULL)
    {
        visitar(a->info);
        preorden(a->izq);
        preorden(a->der);
    }
}

void inorden(Nodo *a)
{
    if (a != NULL)
    {
        inorden(a->izq);
        visitar(a->info);
        inorden(a->der);
    }
}

void postorden(Nodo *a)
{
    if (a != NULL)
    {
        postorden(a->izq);
        postorden(a->der);
        visitar(a->info);
    }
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

void liberar(Nodo *a)          /* postorden: los hijos antes que el padre */
{
    if (a != NULL)
    {
        liberar(a->izq);
        liberar(a->der);
        free(a);
    }
}

/* AÑADIDO: árbol de prueba A(B(D,E),C(-,F)) */
int main(void)
{
    Nodo *a = nuevo('A', nuevo('B', nuevo('D', NULL, NULL), nuevo('E', NULL, NULL)),
                    nuevo('C', NULL, nuevo('F', NULL, NULL)));
    printf("Preorden:  "); preorden(a);  printf("\n");
    printf("Inorden:   "); inorden(a);   printf("\n");
    printf("Postorden: "); postorden(a); printf("\n");
    liberar(a);
    return 0;
}
