/*
 * Problema 14.8 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 332-333
 *
 * Enunciado:
 *   Eliminar las claves de los árboles construidos en el ejercicio 14.7 en
 *   el orden primero en entrar primero en salir.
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
 * Árboles transcritos de la figura de la página 332, uno por cada borrado
 *   (orden de inserción del 14.7).
 *
 * RECONSTRUIDA: los apartados c) y d) están en la página web del libro
 *   (página 332), que no está disponible. Se calcularon con el programa
 *   de abajo y se añaden al final de la solución.
 *
 * OBSERVACIÓN: en b) el primer árbol pone 60(40,50), que no es de búsqueda;
 *   el árbol AVL de 5..60 es 30(10(5,20),50(40,60)). Además entre
 *   30(20,50(40,60)) y 50(40,60) falta el paso del borrado del 20. Se
 *   transcribe la figura tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (apartado c y d se encuentra en la página Web del libro)
 *
 * a) 40(20(10,-),80(70,100))
 *    40(20,80(70,100))
 *    40(20,80(70,-))
 *    70(40,80)
 *    70(40,-)
 *    70
 *
 * b) 30(10(5,20),60(40,50))
 *    30(10(-,20),50(40,60))
 *    30(20,50(40,60))
 *    50(40,60)
 *    50(-,60)
 *    60
 *
 * RECONSTRUIDA (salida del programa de abajo):
 *
 * c) 50(20(5,40),100(60(-,65),110))
 *    60(20(5,40),100(65,110))
 *    60(20(5,40),110(65,-))
 *    60(20(5,-),110(65,-))
 *    60(20,110(65,-))
 *    60(20,65)
 *    60(-,65)
 *    65
 *
 * d) 30(20(10,-),70(50(40,60),90(80,100)))
 *    70(30(20,50(40,60)),90(80,100))
 *    70(30(20,50(40,60)),90(80,-))
 *    70(50(30(-,40),60),90(80,-))
 *    50(30(-,40),70(60,80))
 *    50(40,70(60,80))
 *    50(40,70(60,-))
 *    60(50,70)
 *    60(50,-)
 *    60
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

/* AÑADIDO: construye cada árbol del 14.7 y lo escribe tras cada borrado,
   en el orden de inserción (primero en entrar, primero en salir) */
int main(void)
{
    int k, i;
    Nodo *a;
    for (k = 0; k < 4; k++)
    {
        a = NULL;
        for (i = 0; i < ncl[k]; i++)
            a = insertar(a, claves[k][i]);
        printf("%c) ", 'a' + k);
        escribe(a);
        printf("\n");
        for (i = 0; i < ncl[k] - 1; i++)
        {
            a = borrar(a, claves[k][i]);
            printf("   ");
            escribe(a);
            printf("\n");
        }
        a = borrar(a, claves[k][ncl[k] - 1]);
    }
    return 0;
}
