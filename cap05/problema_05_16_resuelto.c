/*
 * Problema 5.16 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Páginas 114-116
 *
 * Enunciado:
 *   Escribir y analizar el método de ordenación del monton máximo. Escriba
 *   además una función que rellene aleatoriamente de datos el vector a
 *   ordenar y nos presente los resultados ya ordenados.
 *
 * Complejidad (según el libro): monton hace del orden de n llamadas a
 *   hundir, y hundir es O(log2 n) porque m se duplica en cada vuelta:
 *   O(n log2 n).
 *
 * Cambios de portabilidad respecto al libro:
 *   - Se quita system("PAUSE") (solo Windows).
 * Correcciones (el código del libro no compila):
 *   - La macro "randomize" tenía los paréntesis mal puestos
 *     ("(srand time ( NULL ) ) )"). Se usa srand(time(NULL)) directamente.
 *   - "int main" sin paréntesis -> int main(void).
 *   - El libro imprime "%/d", que no es un formato válido (errata). Se usa
 *     "%7d", el ancho que usa la función Escribe del problema 5.14.
 * El libro muestra una traza de ejecución aleatoria con escrituras extra
 * dentro de monton; no se puede reproducir (los datos son aleatorios).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define Max2 100   /* tamaño del array; se usan las posiciones 1..n */
#define random(num) (rand() % (num))   /* como en el libro */

/* Hunde a[primero] dentro del montón a[primero..ultimo]: mientras sea
   menor que su hijo mayor, sube ese hijo y baja un nivel. Los hijos de la
   posición p están en 2p y 2p+1 (por eso no se usa la posición 0). */
void hundir(int a[], int primero, int ultimo)
{
    int m;   /* hijo de "primero" con la clave mayor */
    int x;   /* clave que se hunde */
    m = 2 * primero;
    x = a[primero];
    while (m <= ultimo)
    {
        if (m < ultimo)
            if (a[m] < a[m + 1])
                m++;
        if (x >= a[m])          /* x ya está en su sitio */
            m = ultimo + 1;     /* para salir del bucle */
        else
        {
            a[primero] = a[m];
            primero = m;
            m = 2 * primero;
        }
    }
    a[primero] = x;   /* hueco final: aquí va x */
}

/* Ordena a[1..n]: primero construye el montón máximo hundiendo desde
   n/2 hasta 1 (las hojas ya son montones); luego lleva la raíz (el mayor)
   al final, reduce el montón en uno y hunde la nueva raíz. */
void monton(int a[], int n)
{
    int k, x;   /* k: posición; x: temporal para el intercambio */
    for (k = n / 2; k > 0; k--)
        hundir(a, k, n);
    /* se ha construido el montón */
    for (k = n; k > 0; k--)
    {
        x = a[k];
        a[k] = a[1];
        a[1] = x;
        hundir(a, 1, k - 1);
    }
}

void Rellena(int A[], int *n)
{
    int i;
    srand((unsigned) time(NULL));   /* CORRECCIÓN: antes la macro randomize rota */
    *n = random(Max2);
    for (i = 1; i <= (*n); i++)
        A[i] = random(Max2);
}

void Escribe(int A[], int n)
{
    int i;
    for (i = 1; i <= n; i++)
        if ((i) % 10 == 0)
            printf("%7d\n", A[i]);   /* CORRECCIÓN: antes "%/d" */
        else
            printf("%7d", A[i]);
}

int main(void)   /* CORRECCIÓN: antes "int main" */
{
    int a[Max2];   /* datos en a[1..n] */
    int n;         /* cantidad de datos */
    Rellena(a, &n);
    printf(" datos desordenados\n");
    Escribe(a, n);
    monton(a, n);
    printf("\n");
    printf(" datos ordenados\n");
    Escribe(a, n);
    printf("\n");   /* CAMBIO: en lugar de system("PAUSE") */
    return 0;
}
