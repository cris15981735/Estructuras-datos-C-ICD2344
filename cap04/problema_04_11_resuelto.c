/*
 * Problema 4.11 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 82-85
 *
 * Enunciado:
 *   Un número Natural p se dice que es p-Extraño, si se cumple la siguiente
 *   condición: la suma de los dígitos que ocupan un lugar par es igual a p
 *   veces la suma de los dígitos que ocupan un lugar impar.
 *
 *   Escribir un programa que genere y escriba todos los números p-extraños
 *   de como máximo max dígitos (p es un dato). Modifique el apartado a para
 *   calcular el número p-Extraño más cercano a un número natural d de n1
 *   dígitos
 *       1 <= n1 <= max (dato). Para su cálculo debe usar la siguiente
 *       definición de distancia:
 *       Si x es un número natural de n1 dígitos y d es un número natural de
 *       n2 dígitos.
 *       si n1 != n2     distancia(x,d,n1,n2) = infinito
 *       si n1 = n2 = n  distancia(x,d,n,n) = SUMA(i=1..n) abs(x(i) - d(i))*2^i
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void).
 * Correcciones:
 *   - "Soluciones s" sin struct (C++): se usa struct Soluciones.
 *   - En Distancia el bucle usaba "I" en vez de "i".
 *   - (int)fabs(entero) -> abs(entero), mismo resultado sin advertencia.
 */
#include <stdio.h>
#include <stdlib.h>   /* abs */

#define Max 5   /* número máximo de dígitos */

/* Mejor número encontrado en el apartado b y su distancia a d. */
struct Soluciones
{
    int a[Max], Distancia;
};
struct Soluciones s;   /* CORRECCIÓN: faltaba struct */
int d[Max];            /* dígitos del número dato d (apartado b) */

/* Copia a en b. */
void CopiaArray(int a[Max], int b[Max])
{
    int i;
    for (i = 0; i < Max; i++)
        b[i] = a[i];
}

/* Escribe los dígitos a[0..n]. */
void Escribir(int a[Max], int n)
{
    int i;
    for (i = 0; i <= n; i++)
        printf("%1d", a[i]);
    printf("\n");
}

/* ¿a[0..n] es p-extraño? Con índices desde 0, la posición i ocupa el lugar
   i+1: los índices impares son lugares pares (s1) y los pares, impares (s2). */
int Solucion(int a[Max], int n, int p)
{
    int i = 0, s1 = 0, s2 = 0;   /* s1: lugares pares; s2: lugares impares */
    for (; i <= n; i++)
        if (i % 2 == 1)
            s1 += a[i];
        else
            s2 += a[i];
    return (s1 == p * s2);
}

/* Distancia del enunciado entre a[0..n] y d; n1 es el último índice de d.
   32767 hace de "infinito" cuando las longitudes difieren. */
int Distancia(int a[Max], int n, int n1)
{
    int i, s, Pot;   /* s: suma; Pot: 2^(i+1) */
    if (n1 == n)
    {
        s = 0;
        Pot = 2;
        for (i = 0; i <= n; i++)   /* CORRECCIÓN: antes "I <= n" */
        {
            s += abs(a[i] - d[i]) * Pot;
            Pot *= 2;
        }
        return (s);
    }
    return (32767);
}

/* Apartado a: genera todos los números de hasta Max dígitos poniendo cada
   dígito 0..9 en la posición n; escribe los que son p-extraños. */
void Ensayar(int a[Max], int n, int p)
{
    int i;   /* dígito que se prueba */
    if (n < Max)
        for (i = 0; i <= 9; i++)
        {
            a[n] = i;
            if (Solucion(a, n, p))
                Escribir(a, n);
            Ensayar(a, n + 1, p);
            a[n] = 0;   /* para probar con otro dígito */
        }
}

/* Apartado b: igual que Ensayar, pero en vez de escribir guarda en s el
   p-extraño más cercano a d. */
void Ensayarb(int a[Max], int n, int n1, int p)
{
    int i, Dis;   /* Dis: distancia del candidato a d */
    if (n < Max)
        for (i = 0; i <= 9; i++)
        {
            a[n] = i;
            if (Solucion(a, n, p))
            {
                Dis = Distancia(a, n, n1);
                if (Dis < s.Distancia)
                {
                    CopiaArray(a, s.a);
                    s.Distancia = Dis;
                }
            }
            Ensayarb(a, n + 1, n1, p);
            a[n] = 0;   /* para probar con otro dígito */
        }
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    int i;
    int p;        /* factor p */
    int a[Max];   /* número en construcción, un dígito por posición */
    int n1;       /* número de dígitos de d */

    do
    {
        printf(" dato p ");
        scanf("%d", &p);
    } while (p <= 0);
    Ensayar(a, 0, p);
    printf(" parte b\n ");

    do
    {
        printf(" dato n ");
        scanf("%d", &n1);
    } while ((n1 < 1) || (n1 > Max));
    for (i = 0; i < n1; i++)
    {
        scanf("%d", &d[i]);
        s.a[i] = 0;
    }
    s.Distancia = 32767;
    Ensayarb(a, 0, n1 - 1, p);
    printf(" optimo");
    Escribir(s.a, n1 - 1);
    return 0;
}
