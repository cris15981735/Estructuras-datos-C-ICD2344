/*
 * Problema 13.5 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 298-299
 *
 * Enunciado:
 *   Diseñar una función que permita comprobar si son iguales dos árboles; es
 *   decir, tengan la misma estructura de nodos y éstos el mismo contenido.
 *
 * Análisis (libro): función recursiva que compara nodo a nodo. Termina
 * cuando acaba uno de los árboles, cuando acaban ambos o cuando la
 * información difiere. Solo si acaban a la vez y nunca difirió devuelve
 * verdad.
 *
 * CAMBIO: se añaden llaves a los if anidados (mismo significado; evitan el
 *   aviso de "else" ambiguo).
 * AÑADIDO: includes y main de prueba (el libro pone "..." tras los
 *   #define).
 */
#include <stdio.h>
#include <stdlib.h>

#define True 1
#define False 0

typedef struct Arbol
{
    int info;                  /* dato del nodo */
    struct Arbol *izq;         /* subárbol izquierdo */
    struct Arbol *der;         /* subárbol derecho */
} arbol;

/* Implementación de la función */
int iguales(arbol *a, arbol *b)
{
    if (a == NULL)
    {
        if (b == NULL)
            return True;       /* terminan los dos a la vez */
        else
            return False;
    }
    else
    {
        if (b == NULL)
            return False;
        else if (a->info != b->info)
            return False;
        else
            return iguales(a->izq, b->izq) &&
                   iguales(a->der, b->der);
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
    arbol *a = ejemplo(), *b = ejemplo();
    printf("iguales(a, b): %d\n", iguales(a, b));
    b->der->der->info = 5;     /* cambia un dato */
    printf("tras cambiar un dato: %d\n", iguales(a, b));
    b = ejemplo();
    b->izq->der = nodo(4, NULL, NULL);   /* mismos datos más un nodo */
    printf("con un nodo de más: %d\n", iguales(a, b));
    return 0;
}
