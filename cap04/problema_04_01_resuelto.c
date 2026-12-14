/*
 * Problema 4.1 (resuelto) - Capítulo 4, "Problemas básicos"
 * Páginas 62-63
 *
 * Enunciado:
 *   Escriba una función recursiva que calcule el factorial de un número
 *   entero positivo y una función recursiva y una iterativa que calcule los
 *   números de Fibonacci; a continuación escriba un programa C que mediante
 *   recursividad indirecta decida si un número es par o impar.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void).
 * Correcciones:
 *   - FibonacciIterativa declaraba "long a1 = 0;a2 = 1; a3, i;", que no
 *     compila (a2, a3 e i quedan sin declarar). Se usan comas.
 */
#include <stdio.h>

/* n! = n * (n-1)!, con 0! = 1 como caso base. */
long Factorial(int n)
{
    if (n == 0)
        return 1;
    else
        return (n * Factorial(n - 1));
}

/* F(n) = F(n-1) + F(n-2), con F(0) = 0 y F(1) = 1.
   Es exponencial: recalcula muchas veces los mismos términos. */
long Fibonacci(int n)
{
    if (n == 0 || n == 1)
        return (n);
    else
        return (Fibonacci(n - 1) + Fibonacci(n - 2));
}

/* Versión iterativa O(n): guarda solo los dos términos anteriores. */
long FibonacciIterativa(int n)
{
    long a1 = 0, a2 = 1, a3, i;   /* CORRECCIÓN: comas en vez de ';' */
    /* a1 y a2: dos términos consecutivos; a3: el siguiente; i: contador */
    for (i = 1; i <= n; i++)
    {
        a3 = a1 + a2;
        a1 = a2;
        a2 = a3;
    }
    return (a1);   /* tras n pasos, a1 = F(n) */
}

int par(int n);
int impar(int n);

int main(void)   /* CAMBIO: antes void main(void) */
{
    int n;   /* número leído (>= 0) */
    do
    {
        printf("Introduzca número positivo: ");
        scanf("%d", &n);
    } while (n < 0);
    if (par(n))
        printf(" es par\n");
    else
        printf(" es impar\n");

    /* AÑADIDO: prueba de las otras tres funciones, no está en el libro. */
    printf("Factorial(10) = %ld\n", Factorial(10));
    printf("Fibonacci(20) = %ld, iterativa = %ld\n",
           Fibonacci(20), FibonacciIterativa(20));
    return 0;
}

/* Recursividad indirecta: par llama a impar y viceversa, bajando n en 1
   hasta llegar a 0, que es par. */
int par(int n)
{
    if (n == 0)
        return 1;
    else
        return impar(n - 1);
}

int impar(int n)
{
    if (n == 0)
        return 0;
    else
        return par(n - 1);
}
