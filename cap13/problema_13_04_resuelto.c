/*
 * Problema 13.4 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 297-298
 *
 * Enunciado (enunciado reescrito):
 *   Escribir una función para dibujar un árbol en pantalla de la siguiente
 *   forma:
 *   [figura del libro: el árbol tumbado, con la raíz a la izquierda]
 *
 * Análisis (libro): recorrido en inorden (primero el subárbol derecho).
 * La columna depende del nivel (espacios delante) y la fila sale del
 * recorrido recursivo: lo primero que se escribe es el nodo más a la
 * derecha.
 * Enunciado reescrito: la figura del enunciado no se puede transcribir;
 *   se describe entre corchetes. La "Ejecución" del libro también es una
 *   figura.
 * AÑADIDO: includes, tipo arbol del 13.5 y main de prueba.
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

void dibujar(arbol *a, int nivel)
{
    int i;
    if (a != NULL)
    {
        dibujar(a->der, nivel + 1);              /* la derecha queda arriba */
        for (i = 1; i <= nivel; i++)
            printf("                ");          /* sangría según el nivel */
        printf("%d\n", a->info);
        dibujar(a->izq, nivel + 1);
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
    dibujar(ejemplo(), 0);
    return 0;
}
