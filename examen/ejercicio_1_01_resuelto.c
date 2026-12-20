/*
 * Ejercicio de examen 1.1 (resuelto) - "Ejercicios de examen" (final del libro)
 * Página 433
 *
 * Enunciado:
 *   Escribir un algoritmo que triangule una matriz cuadrada y hallar su
 *   determinante. En las matrices cuadradas el valor del determinante
 *   coincide con el producto de los elementos de la diagonal de la matriz
 *   triangulada, multiplicado por -1 tantas veces como hayamos intercambiado
 *   filas al triangular la matriz.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 433),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * El proceso de triangulación y cálculo del determinante tiene las siguientes operaciones:
 *
 * • Inicializar signo a 1
 * • Desde k igual a 0 hasta n-2 hacer:
 *   a) Localizar entre las filas, desde k a n-1, aquella donde se encuentra el pivote, que será el elemento mayor existente en la
 *      columna k.
 *   b) Si la fila k no es la que tiene el mayor elemento en la columna k, intercambiar las filas. Cuando se intercambia se mul-
 *      tiplica por -1 el valor de la variable signo.
 *   c) Utilizar el pivote para convertir en cero los elementos situados por debajo en esa misma columna. El determinante de
 *      una matriz no cambia si se sustituye una fila por esa misma fila a la que se suma otra de las filas multiplicada por un
 *      factor cualquiera.
 * • Asignar al determinante el valor de signo por el producto de los elementos de la diagonal de la matriz triangulada.
 *
 * Codificación (Se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <math.h>

#define MAX 10                 /* orden máximo de la matriz */

/* Triangula a (orden n) por eliminación con pivote: en cada columna k se
   elige como pivote el mayor elemento (en valor absoluto) desde la fila k
   hacia abajo. Devuelve signo: +1 o -1 según el número de intercambios. */
int Triangular(double a[MAX][MAX], int n)
{
    int signo = 1, i, j, k, fp;    /* fp: fila del pivote */
    double aux, factor;
    for (k = 0; k <= n - 2; k++)
    {
        /* a) fila del pivote */
        fp = k;
        for (i = k + 1; i < n; i++)
            if (fabs(a[i][k]) > fabs(a[fp][k]))
                fp = i;
        /* b) intercambio de filas: cambia el signo del determinante */
        if (fp != k)
        {
            for (j = 0; j < n; j++)
            {
                aux = a[k][j];
                a[k][j] = a[fp][j];
                a[fp][j] = aux;
            }
            signo = -signo;
        }
        if (a[k][k] == 0)      /* columna de ceros: el determinante es 0 */
            continue;
        /* c) ceros bajo el pivote: fila i = fila i - factor * fila k, que
           no cambia el determinante */
        for (i = k + 1; i < n; i++)
        {
            factor = a[i][k] / a[k][k];
            for (j = k; j < n; j++)
                a[i][j] -= factor * a[k][j];
        }
    }
    return signo;
}

/* Determinante = signo * producto de la diagonal de la triangulada */
double Determinante(double a[MAX][MAX], int n)
{
    double det = Triangular(a, n);
    int i;
    for (i = 0; i < n; i++)
        det *= a[i][i];
    if (det == 0)
        det = 0;               /* evita escribir -0 */
    return det;
}

int main(void)
{
    double a[MAX][MAX];
    int n, i, j;
    printf("Orden de la matriz (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;
    printf("Elementos por filas:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (scanf("%lf", &a[i][j]) != 1)
                return 1;
    printf("Determinante: %g\n", Determinante(a, n));
    printf("Matriz triangulada:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%9.3f", a[i][j]);
        printf("\n");
    }
    return 0;
}
