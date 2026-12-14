/*
 * Problema 13.7 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 299-300
 *
 * Enunciado:
 *   Diseñar una función que permita determinar la altura de un árbol.
 *
 * Análisis (libro): la altura es el máximo de las alturas de los nodos; en
 * cada nodo se toma el subárbol más alto y se le suma 1. Tipo arbol del
 * 13.5.
 *
 * Correcciones:
 *   - altura llama a mayor antes de que se declare (en C11 no hay
 *     declaración implícita): se añade el prototipo.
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

int mayor(int n1, int n2);    /* CORRECCIÓN: prototipo */

int altura(arbol *a)
{
    if (a != NULL)
        return 1 + mayor(altura(a->izq), altura(a->der));
    else
        return 0;              /* árbol vacío */
}

int mayor(int n1, int n2)
{
    if (n1 > n2)
        return n1;
    else
        return n2;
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
    printf("altura: %d\n", altura(ejemplo()));   /* 1-7-3-30: 4 */
    printf("altura del vacío: %d\n", altura(NULL));
    return 0;
}
