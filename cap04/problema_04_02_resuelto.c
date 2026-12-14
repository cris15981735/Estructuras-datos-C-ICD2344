/*
 * Problema 4.2 (resuelto) - Capítulo 4, "Problemas básicos"
 * Páginas 63-64
 *
 * Enunciado:
 *   Escriba funciones del tipo "divide y vence" para resolver los siguientes
 *   problemas: sumar los dígitos de un número natural; calcular el máximo
 *   común divisor de dos números naturales positivos y calcular el producto
 *   de dos números naturales.
 *
 * El libro solo da las funciones. Se añade un main de prueba (AÑADIDO).
 * Correcciones:
 *   - Producto usaba "if (b = 0)": asigna en vez de comparar, la condición
 *     es siempre falsa y la recursión no termina. Se usa b == 0.
 */
#include <stdio.h>

/* Suma de dígitos: último dígito (n % 10) + suma de los demás (n / 10). */
int SumaRecursiva(int n)
{
    if (n <= 0)
        return 0;
    else
        return (SumaRecursiva(n / 10) + n % 10);
}

/* Algoritmo de Euclides recursivo: mcd(m, n) = mcd(n, m % n).
   Si m < n se intercambian para que el primero sea el mayor. */
int Mcd(int m, int n)
{
    if (n <= m && m % n == 0)
        return n;
    else if (m < n)
        return Mcd(n, m);
    else
        return Mcd(n, m % n);
}

/* a * b = a + a * (b - 1), con a * 0 = 0. */
int Producto(int a, int b)
{
    if (b == 0)   /* CORRECCIÓN: antes b = 0 */
        return 0;
    else
        return (a + Producto(a, b - 1));
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    printf("SumaRecursiva(1234) = %d (esperado 10)\n", SumaRecursiva(1234));
    printf("Mcd(48, 18) = %d (esperado 6)\n", Mcd(48, 18));
    printf("Producto(7, 6) = %d (esperado 42)\n", Producto(7, 6));
    return 0;
}
