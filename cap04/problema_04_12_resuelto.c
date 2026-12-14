/*
 * Problema 4.12 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 85-87
 *
 * Enunciado:
 *   Dadas las letras del abecedario a, b, c, d, e, f, g, h, i, j y dos
 *   dúmeros enteros 0 < n <= m <= 10, escribir un programa que calcule las
 *   variaciones de los m primeros elementos tomados de n en n.
 *
 * Cambios de portabilidad respecto al libro:
 *   - Se quitan system("cls") y system("PAUSE") (solo existen en Windows).
 *   - int main(int argc, char *argv[]) -> int main(void) (no se usaban).
 * Correcciones:
 *   - Varias funciones se declaraban int pero no devolvían nada: se
 *     declaran void.
 * Diferencia con la salida del libro: el libro termina con "Presione una
 *   tecla para continuar..." (lo imprimía system("PAUSE")).
 */
#include <stdio.h>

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

/* j es aceptable en la posición i si no aparece en a[0..i-1]. */
int AceptableVariacion(int i, int j)
{
    int k, sw = 1;   /* sw pasa a 0 al encontrar j repetido */
    for (k = 0; k < i && sw; k++)
        sw = (a[k] != j);
    return sw;
}

/* Todas las soluciones: en la posición i se prueba cada elemento j < m. */
void Variaciones(int m, int n, int i)
{
    int j;
    for (j = 0; j < m; j++)
        if (AceptableVariacion(i, j))
        {
            Anota(i, j);
            if (i == nmenosuno)
                EscribeVector(n);
            else
                Variaciones(m, n, i + 1);
            Borra(i, j);
        }
}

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
    Variaciones(m, n, 0);
    /* CAMBIO: aquí el libro llamaba a system("PAUSE") */
    return 0;
}
