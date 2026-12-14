/*
 * Problema 13.6 (resuelto) - Capítulo 13, "Problemas básicos"
 * Página 299
 *
 * Enunciado:
 *   Escribir una función que permita contar las hojas de un árbol.
 *
 * Análisis (libro): se recorre el árbol contando solo los nodos sin hijos.
 * En la llamada inicial cont debe valer 0. Tipo arbol del 13.5.
 *
 * CAMBIO: se añaden llaves al if exterior (mismo significado; evitan el
 *   aviso de "else" ambiguo).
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

void contarhojas(arbol *a, int *cont)
{
    if (a != NULL)
    {
        if ((a->izq == NULL) && (a->der == NULL))
            *cont = *cont + 1; /* es una hoja */
        else
        {
            contarhojas(a->izq, cont);
            contarhojas(a->der, cont);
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

/* AÑADIDO: main de prueba */
int main(void)
{
    int cont = 0;              /* debe empezar en 0 */
    contarhojas(ejemplo(), &cont);
    printf("hojas: %d\n", cont);   /* 30 20 9 6 -> 4 */
    return 0;
}
