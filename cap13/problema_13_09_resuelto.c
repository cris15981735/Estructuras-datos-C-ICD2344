/*
 * Problema 13.9 (resuelto) - Capítulo 13, "Problemas básicos"
 * Página 301
 *
 * Enunciado:
 *   Escriba un módulo de programa que muestre todos los nodos de un árbol
 *   que estén entre dos niveles dados p y q (ambos inclusive 0<= p <q)
 *
 * Análisis (libro): con la raíz en el nivel 0, se escribe el nodo cuando
 * p <= 0 y q >= 0, restando 1 a p y a q en cada llamada recursiva. Tipo
 * arbol del 13.5.
 *
 * CAMBIO: se añaden llaves a los if anidados (mismo significado; evitan el
 *   aviso de "else" ambiguo).
 * Diferencia con el libro: para el árbol del 13.8 y los niveles 1 a 3 el
 *   libro muestra "7, 18, 3, 9, 6, 30, 20" (orden por niveles), pero el
 *   código recorre en preorden y escribe "7, 3, 30, 20, 18, 9, 6, ".
 *   Mismos nodos, otro orden. Se conserva el código.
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

void arbolentre(arbol *a, int p, int q)
{
    if (a != NULL)
    {
        if (p > 0)             /* aún no se llega al nivel p */
        {
            arbolentre(a->izq, p - 1, q - 1);
            arbolentre(a->der, p - 1, q - 1);
        }
        else if ((p <= 0) && (q >= 0))   /* entre p y q: se escribe */
        {
            printf("%d, ", a->info);
            arbolentre(a->izq, p - 1, q - 1);
            arbolentre(a->der, p - 1, q - 1);
        }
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

/* AÑADIDO: main de prueba: árbol del 13.8, niveles 1 a 3 */
int main(void)
{
    arbolentre(ejemplo(), 1, 3);
    printf("\n");
    return 0;
}
