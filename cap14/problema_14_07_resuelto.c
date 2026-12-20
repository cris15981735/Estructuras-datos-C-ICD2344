/*
 * Problema 14.7 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 331-332
 *
 * Enunciado:
 *   Insertar las claves en el orden indicado a fin de incorporarlas a un
 *   árbol AVL. a) 10 , 100 , 20 , 80, 40 70 b) 5 , 10, 20, 30, 40, 50, 60 c)
 *   50, 100, 40, 5, 110, 20, 60, 65 d) 10, 100, 20, 90, 30, 80, 40, 70, 50,
 *   60
 *
 * El libro no da código C para este problema: la solución es una serie de
 *   figuras, que se transcriben en el comentario de abajo.
 *
 * AÑADIDO: programa con un árbol AVL (inserción, y borrado que sustituye
 *   un nodo con dos hijos por el menor de su derecha, como en el 14.12)
 *   que escribe estos mismos árboles. En a) y b) da los mismos árboles que
 *   el libro (salvo lo indicado en OBSERVACIÓN).
 *
 * Notación de los árboles transcritos de las figuras:
 *   raíz(izquierdo,derecho); "-" es un subárbol vacío y una hoja se escribe
 *   solo con su clave.
 *
 * Árboles transcritos de las figuras de las páginas 331-332, uno por cada
 *   inserción.
 *
 * RECONSTRUIDA: los apartados c) y d) están en la página web del libro
 *   (página 331), que no está disponible. Se calcularon con el programa
 *   de abajo y se añaden al final de la solución.
 *
 * OBSERVACIÓN: en el apartado b) el libro solo muestra los árboles hasta la
 *   inserción del 40; faltan el 50 y el 60.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (apartado c y d se encuentra en la página Web del libro)
 *
 * a) 10
 *    10(-,100)
 *    20(10,100)
 *    20(10,100(80,-))
 *    20(10,80(40,100))
 *    40(20(10,-),80(70,100))
 *
 * b) 5
 *    5(-,10)
 *    10(5,20)
 *    10(5,20(-,30))
 *    10(5,30(20,40))
 *
 * RECONSTRUIDA (salida del programa de abajo):
 *
 * c) 50
 *    50(-,100)
 *    50(40,100)
 *    50(40(5,-),100)
 *    50(40(5,-),100(-,110))
 *    50(20(5,40),100(-,110))
 *    50(20(5,40),100(60,110))
 *    50(20(5,40),100(60(-,65),110))
 *
 * d) 10
 *    10(-,100)
 *    20(10,100)
 *    20(10,100(90,-))
 *    20(10,90(30,100))
 *    30(20(10,-),90(80,100))
 *    30(20(10,-),90(80(40,-),100))
 *    30(20(10,-),90(70(40,80),100))
 *    30(20(10,-),70(40(-,50),90(80,100)))
 *    30(20(10,-),70(50(40,60),90(80,100)))
 */
#include <stdio.h>
#include <stdlib.h>

/* Árbol AVL con la altura guardada en cada nodo. El factor de equilibrio
   es altura(der) - altura(izq) y debe quedar entre -1 y 1. */
typedef struct Nodo
{
    int clave, altura;
    struct Nodo *izq, *der;
} Nodo;

int altura(Nodo *a) { return a == NULL ? 0 : a->altura; }

int fe(Nodo *a) { return altura(a->der) - altura(a->izq); }

void actualiza(Nodo *a)
{
    int hi = altura(a->izq), hd = altura(a->der);
    a->altura = 1 + (hi > hd ? hi : hd);
}

Nodo *rotaDer(Nodo *a)         /* el hijo izquierdo sube */
{
    Nodo *b = a->izq;
    a->izq = b->der;
    b->der = a;
    actualiza(a);
    actualiza(b);
    return b;
}

Nodo *rotaIzq(Nodo *a)         /* el hijo derecho sube */
{
    Nodo *b = a->der;
    a->der = b->izq;
    b->izq = a;
    actualiza(a);
    actualiza(b);
    return b;
}

/* Reequilibra a tras una inserción o un borrado en uno de sus subárboles.
   Si el hijo alto está inclinado hacia el otro lado, la rotación es doble
   (izquierda-derecha o derecha-izquierda); si no, simple. */
Nodo *equilibra(Nodo *a)
{
    actualiza(a);
    if (fe(a) < -1)
    {
        if (fe(a->izq) > 0)
            a->izq = rotaIzq(a->izq);
        return rotaDer(a);
    }
    if (fe(a) > 1)
    {
        if (fe(a->der) < 0)
            a->der = rotaDer(a->der);
        return rotaIzq(a);
    }
    return a;
}

Nodo *insertar(Nodo *a, int c)
{
    if (a == NULL)
    {
        a = malloc(sizeof(Nodo));
        if (a == NULL)
            exit(1);
        a->clave = c;
        a->altura = 1;
        a->izq = a->der = NULL;
        return a;
    }
    if (c < a->clave)
        a->izq = insertar(a->izq, c);
    else if (c > a->clave)
        a->der = insertar(a->der, c);
    return equilibra(a);
}

/* Borra c. Un nodo con dos hijos se sustituye por el menor de su subárbol
   derecho, como la función menor del problema 14.12. */
Nodo *borrar(Nodo *a, int c)
{
    Nodo *q;
    if (a == NULL)
        return NULL;
    if (c < a->clave)
        a->izq = borrar(a->izq, c);
    else if (c > a->clave)
        a->der = borrar(a->der, c);
    else if (a->izq == NULL || a->der == NULL)
    {
        q = a->izq != NULL ? a->izq : a->der;
        free(a);
        return q;
    }
    else
    {
        for (q = a->der; q->izq != NULL; q = q->izq)
            ;
        a->clave = q->clave;
        a->der = borrar(a->der, q->clave);
    }
    return equilibra(a);
}

/* Escribe el árbol con la notación de la solución: raíz(izq,der), "-" es
   un subárbol vacío y una hoja es solo su clave. */
void escribe(Nodo *a)
{
    if (a == NULL)
    {
        printf("-");
        return;
    }
    printf("%d", a->clave);
    if (a->izq != NULL || a->der != NULL)
    {
        printf("(");
        escribe(a->izq);
        printf(",");
        escribe(a->der);
        printf(")");
    }
}

/* Claves de los apartados a) a d) del problema 14.7 */
int claves[4][10] = {{10, 100, 20, 80, 40, 70},
                     {5, 10, 20, 30, 40, 50, 60},
                     {50, 100, 40, 5, 110, 20, 60, 65},
                     {10, 100, 20, 90, 30, 80, 40, 70, 50, 60}};
int ncl[4] = {6, 7, 8, 10};    /* cuántas claves tiene cada apartado */

/* AÑADIDO: escribe el árbol tras cada inserción de cada apartado */
int main(void)
{
    int k, i;
    Nodo *a;
    for (k = 0; k < 4; k++)
    {
        a = NULL;
        printf("%c) ", 'a' + k);
        for (i = 0; i < ncl[k]; i++)
        {
            a = insertar(a, claves[k][i]);
            if (i > 0)
                printf("   ");
            escribe(a);
            printf("\n");
        }
        while (a != NULL)          /* libera el árbol */
            a = borrar(a, a->clave);
    }
    return 0;
}
