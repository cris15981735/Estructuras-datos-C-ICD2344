/*
 * Problema 13.8 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 300-301
 *
 * Enunciado:
 *   Escribir un una función que muestre todos los nodos de un árbol que se
 *   encuentran en un nivel dado.
 *
 * Análisis (libro): con la raíz en el nivel 0, en cada llamada recursiva
 * se resta 1 al nivel y se escribe el nodo cuando el nivel llega a 0. Tipo
 * arbol del 13.5. El libro da además el fragmento de llamada (leer el
 * nivel y llamar a la función) y, como ejecución, la figura del árbol
 * usado (raíz 1; ver ejemplo() abajo).
 *
 * OBSERVACIÓN: en scanf(" %d*c ", &nm) el "*c" probablemente quería ser
 *   "%*c" (descartar el salto de línea). Tal como está, tras el número
 *   scanf espera un '*' literal, no lo encuentra y termina: funciona igual.
 *   Se conserva.
 * AÑADIDO: includes, main con el fragmento de llamada del libro y el árbol
 *   de la figura en lugar de "arbol* c;" sin valor.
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

void nodosdeniveldado(arbol *a, int n)
{
    arbol *aiz;
    arbol *ade;
    if (n < 0)
        printf("error");
    else if (n == 0)
    {
        if (a != NULL)
            printf(" %d ", a->info);   /* llegó al nivel pedido */
    }
    else if (a != NULL)
    {
        aiz = a->izq;
        ade = a->der;
        nodosdeniveldado(aiz, n - 1);
        nodosdeniveldado(ade, n - 1);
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

int main(void)   /* AÑADIDO: el libro da solo el fragmento de llamada */
{
    /* Llamada a la función */
    int nm;                    /* nivel pedido */
    arbol *c;
    c = ejemplo();             /* AÑADIDO */
    printf("Indique el nivel: ");
    if (scanf(" %d*c ", &nm) != 1)   /* AÑADIDO: comprobar la lectura */
        return 1;
    printf("Nodos del nivel %d \n", nm);
    nodosdeniveldado(c, nm);
    printf("\n");
    return 0;
}
