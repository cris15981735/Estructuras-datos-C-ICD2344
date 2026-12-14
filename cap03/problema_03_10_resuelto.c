/*
 * Problema 3.10 (resuelto) - Capítulo 3, "Problemas avanzados"
 * Páginas 49-53
 *
 * Enunciado:
 *   Escribir un programa que resuelva un sistema de n ecuaciones con n
 *   incógnitas por el método de Gauss (Triangularización de matrices).
 *   Calcular su complejidad.
 *
 * Complejidad (según el libro, pág. 53):
 *   leer, escribe: O(n^2) (dos bucles anidados).
 *   eleccion_de_pivote: O(n).
 *   gauss_simple: O(n^3) (tres bucles anidados).
 *   solucion: O(n^2).
 *   Total: O(n^3).
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void).
 *   - "i—" en el texto extraído es el operador i--.
 */
#include <stdio.h>
#include <math.h>   /* fabs; compilar con -lm */

#define m 5   /* tamaño de las matrices; el programa admite n <= m-1 */

void leer(float a[m][m], float b[m], int n);
void gauss_simple(float a[m][m], float b[m], int *error, int n);
void eleccion_de_pivote(float a[m][m], float b[m], int k, int n);
void escribe(float a[m][m], float b[m], int n);
void solucion(float a[m][m], float b[m], float x[m], int n);

int main(void)   /* CAMBIO: antes void main(void) */
{
    int n;           /* número de ecuaciones e incógnitas */
    int i;           /* índice para mostrar la solución */
    int error;       /* 1 si el sistema no es compatible determinado */
    float a[m][m];   /* matriz de coeficientes */
    float b[m];      /* términos independientes */
    float x[m];      /* solución */

    do
    {
        printf("dame valor de n \n");
        scanf("%d", &n);
    } while ((n <= 0) || (n > (m - 1)));
    leer(a, b, n);
    escribe(a, b, n);
    gauss_simple(a, b, &error, n);   /* error sale por puntero */
    printf(" sistema reducido\n");
    escribe(a, b, n);
    if (!error)
    {
        solucion(a, b, x, n);
        printf(" solucion del sistema\n");
        for (i = 0; i < n; i++)
            printf("x[%1d]= %6.2f ", i + 1, x[i]);
        printf("\n");   /* AÑADIDO: salto de línea final */
    }
    else
        printf("error no tiene solucion\n");
    return 0;
}

/* Lee los coeficientes a[i][j] y el término b[i] de cada ecuación. */
void leer(float a[m][m], float b[m], int n)
{
    int i, j;   /* fila (ecuación) y columna (incógnita) */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("valor de a[%1d,%1d]\n", i + 1, j + 1);
            scanf("%f", &a[i][j]);
        }
        printf("introduzca valor de b[%1d]\n", i + 1);
        scanf("%f", &b[i]);
    }
}

/* Triangulariza: para cada columna k elige pivote, divide la fila k por
   a[k][k] (deja un 1 en la diagonal) y hace ceros debajo restando a cada
   fila i la fila k multiplicada por a[i][k]. */
void gauss_simple(float a[m][m], float b[m], int *error, int n)
{
    int i, j, k = 0;   /* i: fila que se reduce; j: columna; k: columna pivote */
    float valor;       /* pivote, y luego el factor a[i][k] */
    float eps = 0.001f; /* bajo este valor el pivote se considera cero */

    *error = 0;   /* falso */
    do
    {
        eleccion_de_pivote(a, b, k, n);
        valor = a[k][k];
        if (fabs(valor) < eps)
        {
            /* toda la columna bajo la diagonal es ~0: no hay solución única */
            printf("error división por cero %f %d\n", valor, k);
            *error = !(*error);
        }
        else
        {
            for (j = k; j < n; j++)
                a[k][j] = a[k][j] / valor;
            b[k] = b[k] / valor;
            for (i = k + 1; i < n; i++)   /* hacer 0 a[i][k] */
            {
                valor = a[i][k];
                for (j = k; j < n; j++)
                    a[i][j] = a[i][j] - a[k][j] * valor;
                b[i] = b[i] - b[k] * valor;
            }
        }
        k++;
    } while ((k < n) && (!(*error)));
}

/* Pivoteo parcial: busca en la columna k, desde la fila k hacia abajo, el
   elemento de mayor valor absoluto y cambia esa fila con la k. Así se evita
   dividir por números pequeños, que amplifican el error de redondeo. */
void eleccion_de_pivote(float a[m][m], float b[m], int k, int n)
{
    int pivo;    /* fila donde está el máximo */
    int i, j;
    float aux;   /* temporal para el intercambio */
    float max;   /* mayor valor absoluto encontrado */

    max = fabs(a[k][k]);
    pivo = k;
    for (i = k + 1; i < n; i++)
        if (fabs(a[i][k]) > max)
        {
            max = fabs(a[i][k]);
            pivo = i;
        }
    if (pivo != k)
    {
        /* desde la columna k: a la izquierda ya son ceros en ambas filas */
        for (j = k; j < n; j++)
        {
            aux = a[k][j];
            a[k][j] = a[pivo][j];
            a[pivo][j] = aux;
        }
        aux = b[k];
        b[k] = b[pivo];
        b[pivo] = aux;
    }
}

/* Escribe el sistema, una ecuación por línea. */
void escribe(float a[m][m], float b[m], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%8.2f", a[i][j]);
        printf("=%7.2f\n", b[i]);
    }
}

/* Sustitución hacia atrás: con el sistema triangular y unos en la diagonal,
   x[i] = b[i] - suma de a[i][j]*x[j] para j > i. Se recorre de abajo arriba
   porque cada x[i] necesita las x[j] ya calculadas. */
void solucion(float a[m][m], float b[m], float x[m], int n)
{
    int i, j;
    for (i = n - 1; i >= 0; i--)
    {
        x[i] = b[i];
        for (j = i + 1; j < n; j++)
            x[i] = x[i] - x[j] * a[i][j];
    }
}
