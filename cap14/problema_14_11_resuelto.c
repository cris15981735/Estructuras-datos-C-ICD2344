/*
 * Problema 14.11 (resuelto) - Capítulo 14, "Problemas básicos"
 * Páginas 338-340
 *
 * Enunciado:
 *   Escribir un programa que lea de un fichero de texto el número de nodos
 *   que tiene un árbol, a continuación, lea también del mismo archivo las
 *   claves del árbol, de tipo entero y ordenadas ascendentemente, y
 *   construya un árbol binario de búsqueda, equilibrado y de mínima altura.
 *
 * Análisis (libro): conocido el total de claves, basta poner la mitad en el
 * subárbol izquierdo, una en la raíz y el resto en el subárbol derecho, es
 * decir, construir el árbol recursivamente en orden izquierda-raíz-derecha
 * leyendo las claves en ese orden.
 *
 * CAMBIO: "int main()" pasa a "int main(void)"; el modo "rt" pasa a "r"
 *   ("t" no es estándar); pausa se marca como usada.
 * AÑADIDO: archivo arminimo.dat en esta carpeta, transcrito de la figura
 *   de la página 339 (11 y luego las 11 claves). Ejecutar desde cap14/.
 * Ejecución del libro: comprobada, la salida coincide (valores en orden y
 *   su nivel: 14 4, 17 3, 21 2, 23 4, 25 3, 34 1, 46 4, 54 3, 60 2, 71 4,
 *   82 3).
 */

/* árbol binario de búsqueda, equilibrado y de mínima altura */

#include <stdio.h>
#include <stdlib.h>

typedef struct Arbol
{
    int e;                     /* clave */
    struct Arbol *izq;
    struct Arbol *der;
} arbol;

int vacio(arbol *a);
void recorreras(arbol *a, int n);
void arbolr(int n, arbol **a, FILE *f);

int main(void)   /* CAMBIO: int main() */
{
    int n;                     /* número de nodos */
    char pausa;
    arbol *a;
    FILE *f;
    if ((f = fopen("arminimo.dat", "r")) == NULL)   /* CAMBIO: "rt" */
    {
        puts("Error de apertura para lectura ");
        exit(1);
    }
    /* el primer entero es el número de nodos */
    fscanf(f, "%d", &n);
    arbolr(n, &a, f);
    fclose(f);
    printf("Valores    Nivel\n");
    recorreras(a, 1);
    pausa = getchar();
    (void)pausa;               /* CAMBIO: evita el aviso de variable no usada */
    return 0;
}

/* Construye en *a un árbol de mínima altura con las n claves siguientes de f */
void arbolr(int n, arbol **a, FILE *f)
{
    int nizq;                  /* nodos que van a la izquierda */
    int nder;                  /* nodos que van a la derecha */
    if (n == 0)
        *a = NULL;             /* no existen datos el árbol es vacío */
    else
    {
        nizq = n / 2;
        nder = n - nizq - 1;
        *a = (arbol *)malloc(sizeof(arbol));
        arbolr(nizq, &(*a)->izq, f);     /* primero las claves menores */
        fscanf(f, "%d ", &(*a)->e);      /* luego la raíz */
        arbolr(nder, &(*a)->der, f);     /* y las mayores */
    }
}

int vacio(arbol *a)
{
    return a == NULL;
}

/* Inorden escribiendo cada clave con su nivel (la raíz es el nivel 1) */
void recorreras(arbol *a, int n)
{
    if (!vacio(a))
    {
        recorreras(a->izq, n + 1);
        printf(" %d           %d\n", a->e, n);
        recorreras(a->der, n + 1);
    }
}
