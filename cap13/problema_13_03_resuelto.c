/*
 * Problema 13.3 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 296-297
 *
 * Enunciado:
 *   Escribir una función que reciba como parámetro un árbol A y devuelva
 *   como resultado otro árbol Aespejo que es el árbol simétrico de A.
 *
 * Análisis (libro): recorrido en preorden haciendo una copia, pero
 * intercambiando entre sí los hijos. El libro lo ilustra con un árbol de
 * raíz 20 y su espejo, y en "Ejecución" muestra una figura (no se
 * transcribe; el main de prueba usa otro árbol).
 *
 * CAMBIO: se quita el ';' doble tras malloc.
 * AÑADIDO: includes y main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: tipo arbol del problema 13.5 */
typedef struct Arbol
{
    int info;                  /* dato del nodo */
    struct Arbol *izq;         /* subárbol izquierdo */
    struct Arbol *der;         /* subárbol derecho */
} arbol;
/* FIN DEPENDENCIA */

void espejo(arbol *a, arbol **aespejo)
{
    arbol *aiz;                /* subárboles del original */
    arbol *ade;
    arbol *aespejoiz;          /* espejos de esos subárboles */
    arbol *aespejode;
    int e;
    if (a == NULL)
        *aespejo = NULL;
    else
    {
        e = a->info;
        aiz = a->izq;
        ade = a->der;
        espejo(aiz, &aespejoiz);
        espejo(ade, &aespejode);
        *aespejo = (arbol *)malloc(sizeof(arbol));
        (*aespejo)->info = e;
        (*aespejo)->der = aespejoiz;   /* los hijos se intercambian */
        (*aespejo)->izq = aespejode;
    }
}

/* AÑADIDO: crea un nodo con sus dos hijos */
arbol *nodo(int info, arbol *izq, arbol *der)
{
    arbol *a = (arbol *)malloc(sizeof(arbol));
    a->info = info;
    a->izq = izq;
    a->der = der;
    return a;
}

/* AÑADIDO: árbol de la figura del problema 13.8 (pág. 301):
           1
         /   \
        7     18
       /     /  \
      3     9    6
     / \
    30  20                                                   */
arbol *ejemplo(void)
{
    return nodo(1, nodo(7, nodo(3, nodo(30, NULL, NULL), nodo(20, NULL, NULL)), NULL),
                nodo(18, nodo(9, NULL, NULL), nodo(6, NULL, NULL)));
}

/* AÑADIDO: escribe el árbol en preorden con paréntesis: raíz(izq,der) */
void escribe(arbol *a)
{
    if (a == NULL)
        printf("-");
    else if (a->izq == NULL && a->der == NULL)
        printf("%d", a->info);
    else
    {
        printf("%d(", a->info);
        escribe(a->izq);
        printf(",");
        escribe(a->der);
        printf(")");
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    arbol *a = ejemplo(), *e;
    espejo(a, &e);
    printf("árbol:  "); escribe(a); printf("\n");
    printf("espejo: "); escribe(e); printf("\n");
    return 0;
}
