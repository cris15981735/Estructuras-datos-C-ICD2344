/*
 * Problema 13.2 (resuelto) - Capítulo 13, "Problemas básicos"
 * Páginas 295-296
 *
 * Enunciado:
 *   Escriba una función que reciba como parámetro un árbol A y devuelva una
 *   copia de él.
 *
 * Análisis (libro): recorrido en preorden recursivo; a la salida de la
 * recursividad se construyen los nodos del nuevo árbol y se les asignan
 * sus valores.
 *
 * Correcciones:
 *   - El nodo copiado recibe "(*acop)->izq = aiz; (*acop)->der = ade;", es
 *     decir, los subárboles del ORIGINAL; las copias acopiz y acopde se
 *     calculan pero no se usan, así que la "copia" comparte todos los nodos
 *     salvo la raíz. Deben ser acopiz y acopde (como hace el 13.3).
 * CAMBIO: se quita el ';' doble tras malloc.
 * AÑADIDO: includes y main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* Estructura de un nodo */
typedef struct Arbol
{
    int info;                  /* dato del nodo */
    struct Arbol *izq;         /* subárbol izquierdo */
    struct Arbol *der;         /* subárbol derecho */
} arbol;

void copiar(arbol *a, arbol **acop)
{
    arbol *aiz;                /* subárboles del original */
    arbol *ade;
    arbol *acopiz;             /* copias de esos subárboles */
    arbol *acopde;
    int e;                     /* dato de la raíz */
    if (a == NULL)
        *acop = NULL;
    else
    {
        e = a->info;
        aiz = a->izq;
        ade = a->der;
        copiar(aiz, &acopiz);
        copiar(ade, &acopde);
        *acop = (arbol *)malloc(sizeof(arbol));
        (*acop)->info = e;
        (*acop)->izq = acopiz;     /* CORRECCIÓN: el libro pone aiz */
        (*acop)->der = acopde;     /* CORRECCIÓN: el libro pone ade */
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

/* AÑADIDO: main de prueba: se modifica el original y la copia no cambia */
int main(void)
{
    arbol *a = ejemplo(), *c;
    copiar(a, &c);
    a->izq->izq->info = 99;    /* cambia el 3 del original */
    printf("original: "); escribe(a); printf("\n");
    printf("copia:    "); escribe(c); printf("\n");
    return 0;
}
