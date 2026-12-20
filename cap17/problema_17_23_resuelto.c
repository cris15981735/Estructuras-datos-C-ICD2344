/*
 * Problema 17.23 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 428-429
 *
 * Enunciado:
 *   Dado un grafo G dirigido y valorado positivamente con n vértice. Se pide
 *   realizar un programa recursivo que encuentre y escriba (si existe) un
 *   camino de longitud l de una ciudad a a otra b.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 429),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: se usa el archivo arcos.dat del 17.22 (ejecutar desde la
 *   carpeta cap17) y se buscan caminos que no repiten vértices.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Se implementa el grafo mediante un array de un número máximo de nodos de listas de adyacencia. La solución del proble-
 *  ma usa las funciones grafovacio, insertarenlista y creargrafo implementadas en el ejercicio 17.22. La función
 *  EncontrarCamino implementa la rcursividad de una forma sencilla: corta la recursividad cuando se encuentra una solución
 *
 * k=0, o cuando se está seguro de que no la hay k<0, y prueba con todos los sucesores de cada nodo en otro caso. La función
 * main se encarga de hacer las correspondientes llamadas.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: declaraciones y funciones grafovacio, insertarenlista y
   creargrafo del problema 17.22 (grafo con listas de adyacencia leído de
   arcos.dat: cada tres números, origen, destino y coste). */
#define n 10
typedef struct Nodo
{
    int v, valor;              /* vértice adyacente y coste del arco */
    struct Nodo* sig;
} Lista;

Lista *g[n];

void grafovacio()
{
    int i;
    for (i = 0; i < n; i++)
        g[i] = NULL;
}

void insertarenlista(Lista **l, int x, int coste)
{
    Lista *nuevo;
    nuevo = (Lista*)malloc(sizeof(Lista));
    if (nuevo == NULL)
        exit(1);
    nuevo->v = x;
    nuevo->valor = coste;
    nuevo->sig = *l;
    *l = nuevo;
}

void creargrafo()
{
    FILE *f;
    int a1, a2, coste;
    if ((f = fopen("arcos.dat", "r")) == NULL)
    {
        printf(" error en archivo texto");
        exit(1);
    }
    while (fscanf(f, "%d %d %d ", &a1, &a2, &coste) == 3)
        insertarenlista(&g[a1], a2, coste);
    fclose(f);
}
/* FIN DEPENDENCIA */

int camino[n];                 /* vértices del camino en construcción */
int ncamino;                   /* cuántos vértices tiene el camino hallado */
int visitado[n];               /* para no repetir vértices */

/* Busca un camino desde v hasta b con longitud k (lo que falta por
   recorrer). La recursión se corta cuando k = 0 (hay solución si se está
   en b) o k < 0 (ya no puede haberla: los costes son positivos). Si no,
   prueba con todos los sucesores de v. p es cuántos vértices lleva el
   camino. Devuelve 1 si encuentra uno. */
int EncontrarCamino(int v, int b, int k, int p)
{
    Lista *a;
    camino[p++] = v;
    if (k == 0)
    {
        ncamino = p;
        return v == b;
    }
    if (k < 0)
        return 0;
    visitado[v] = 1;
    for (a = g[v]; a != NULL; a = a->sig)
        if (!visitado[a->v] && EncontrarCamino(a->v, b, k - a->valor, p))
            return 1;
    visitado[v] = 0;           /* se deshace la anotación (vuelta atrás) */
    return 0;
}

int main(void)
{
    int a, b, l, i;         /* origen, destino, longitud pedida */
    grafovacio();
    creargrafo();
    printf("Ciudad origen, ciudad destino y longitud: ");
    if (scanf("%d %d %d", &a, &b, &l) != 3 || a < 0 || a >= n || b < 0 || b >= n)
        return 1;
    if (EncontrarCamino(a, b, l, 0))
    {
        printf("Camino de longitud %d:", l);
        for (i = 0; i < ncamino; i++)
            printf(" %d", camino[i]);
        printf("\n");
    }
    else
        printf("No existe camino de longitud %d de %d a %d\n", l, a, b);
    return 0;
}
