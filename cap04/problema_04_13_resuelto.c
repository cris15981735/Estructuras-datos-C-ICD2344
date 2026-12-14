/*
 * Problema 4.13 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 87-88
 *
 * Enunciado:
 *   Dadas las letras del abecedario a, b, c, d, e, f, g, h, i, j y dos
 *   dúmeros enteros 0 < n <= m <= 10, escribir un programa que calcule las
 *   Combinaciones de los m primeros elementos tomados de n en n.
 *
 * El libro solo da AceptableCombinacion y Combinaciones; el resto es el
 * programa del problema 4.12 (marcado DEPENDENCIA).
 * Cambios de portabilidad: los mismos del 4.12 (sin system("cls"/"PAUSE")).
 * Correcciones:
 *   - Las funciones se declaraban int sin devolver nada: se declaran void.
 * Salida del libro para m = 3, n = 2: a b / a c / b c.
 */
#include <stdio.h>

/* DEPENDENCIA: declaraciones y funciones del problema 4.12. */
#define max 10   /* número máximo de elementos */

int a[max];      /* a[i] = índice (0..m-1) del elemento puesto en la posición i */
int nmenosuno;   /* n - 1: última posición; al llenarla hay una variación */
char letras[max] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

/* Escribe la variación traduciendo cada índice a su letra. */
void EscribeVector(int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%3c", letras[a[i]]);
    printf("\n");
}

void RellenaVector(int n)
{
    int i;
    for (i = 0; i < n; i++)
        a[i] = 0;
}

void Anota(int i, int j)
{
    a[i] = j;
}

void Borra(int i, int j)
{
    (void) j;      /* AÑADIDO: j no se usa; evita la advertencia */
    a[i] = -1;     /* valor fuera de rango: la posición queda libre */
}

/* FIN DEPENDENCIA */

/* j es aceptable en la posición i si es mayor que todos los anteriores:
   así cada combinación sale una sola vez, en orden creciente. */
int AceptableCombinacion(int i, int j)
{
    int k, sw = 1;   /* sw pasa a 0 si algún a[k] no es menor que j */
    for (k = 0; k < i && sw; k++)
        sw = (a[k] < j);
    return sw;
}

/* Mismo esquema que Variaciones, con el nuevo criterio de aceptación. */
void Combinaciones(int m, int n, int i)
{
    int j;
    for (j = 0; j < m; j++)
        if (AceptableCombinacion(i, j))
        {
            Anota(i, j);
            if (i == nmenosuno)
                EscribeVector(n);
            else
                Combinaciones(m, n, i + 1);
            Borra(i, j);
        }
}

/* DEPENDENCIA: LeeDatos y main del problema 4.12, llamando a Combinaciones. */
/* Lee m y n por puntero, repitiendo hasta que 0 < n <= m. */
void LeeDatos(int *m, int *n)
{
    do
    {
        printf(" datos de m y n m>=n por ejemplo 3   y 2 \n");
        scanf("%d %d", m, n);
    } while (*m <= 0 || *n <= 0 || *m < *n);
}

int main(void)
{
    int n, m;   /* tomar de n en n entre los m primeros */
    LeeDatos(&m, &n);
    nmenosuno = n - 1;
    RellenaVector(n);
    /* CAMBIO: aquí el libro llamaba a system("cls") */
    printf("resultados de la ejecucion\n");
    Combinaciones(m, n, 0);
    /* CAMBIO: aquí el libro llamaba a system("PAUSE") */
    return 0;
}
