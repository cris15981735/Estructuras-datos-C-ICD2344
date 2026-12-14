/*
 * Problema 4.8 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 74-76
 *
 * Enunciado:
 *   Obtener todos los números de m (m <= 9) cifras, todas ellas distintas de
 *   cero y distintas entre sí, de tal forma que el número formado por las n
 *   primeras cifras, cualquiera que sea n (n <= m), sea múltiplo de n. Por
 *   ejemplo para m = 4 son números válidos, entre otros, los siguientes:
 *   1236 ya que 1 es múltiplo de 1, 12 de 2, 123 de 3 y 1236 de 4.
 *   9872 pues 9 es múltiplo de 1, 98 de 2, 987 de 3 y 9872 de 4.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main() -> int main(void).
 * Correcciones (el código del libro no compila en C):
 *   - "case 1,9:" y "case 3,6:" no son válidos en C: se escriben dos case.
 *   - "int(fabs(s))" es un cast de C++: se usa abs(s).
 *   - "Conjunto C" sin struct (C++): se usa struct Conjunto.
 *   - Divisible no devolvía nada si n no estaba en el switch: se añade
 *     return False al final.
 */
#include <stdio.h>
#include <stdlib.h>   /* abs */

#define Maximo 10   /* d[1..9]: como mucho 9 cifras */
#define True 1
#define False 0

int Cont;        /* número de soluciones encontradas */
int d[Maximo];   /* d[i] = i-ésima cifra del número en construcción */

/* DEPENDENCIA: el libro omite la implementación del conjunto ("se usa una
   implementación de conjunto que es omitida"). Se incluye una mínima: un
   entero cuyo bit i indica si el dígito i ya está usado. */
struct Conjunto
{
    int bits;
};
void VaciaConj(struct Conjunto *C) { C->bits = 0; }
int PerteneceConj(int i, struct Conjunto C) { return (C.bits >> i) & 1; }
void AnadeConj(int i, struct Conjunto *C) { C->bits |= 1 << i; }
void BorraConj(int i, struct Conjunto *C) { C->bits &= ~(1 << i); }
/* FIN DEPENDENCIA */

/* ¿El número d[1..n] es divisible por n? Usa las reglas de divisibilidad,
   mirando solo las cifras necesarias (las anteriores ya se comprobaron). */
int Divisible(int n)
{
    int i, s, q;   /* i: índice; s: suma o combinación de cifras; q: resultado */
    switch (n)
    {
    case 1:
    case 9:   /* CORRECCIÓN: antes "case 1,9:" */
        /* todo es divisible por 1; con 9 cifras distintas 1..9 la suma es
           45, que es divisible por 9 */
        return (True);
    case 2:
        return (d[2] % 2 == 0);   /* termina en par */
    case 3:
    case 6:   /* CORRECCIÓN: antes "case 3,6:" */
        s = 0;
        for (i = 1; i <= n; i++)
            s += d[i];
        q = s % 3 == 0;           /* suma de cifras múltiplo de 3 */
        if (n == 6)
            if (q)
                q = d[6] % 2 == 0;   /* por 6: por 3 y además par */
        return q;
    case 4:
        return ((10 * d[3] + d[4]) % 4 == 0);   /* dos últimas cifras */
    case 5:
        return (d[5] == 5);   /* termina en 5 (no hay ceros) */
    case 7:
        s = d[1] - d[4] + d[7] + 3 * (d[6] - d[3]) + 2 * (d[5] - d[2]);
        return (abs(s) % 7 == 0);   /* CORRECCIÓN: antes int(fabs(s)) */
    case 8:
        return ((100 * d[6] + 10 * d[7] + d[8]) % 8 == 0);   /* tres últimas */
    }
    return False;   /* CORRECCIÓN: faltaba un return */
}

void EscribeSolucion(int m)
{
    int i;
    Cont++;
    for (i = 1; i <= m; i++)
        printf(" %d ", d[i]);
    printf("\n");
}

/* Todas las soluciones: prueba cada dígito 1..9 en la posición n.
   C lleva los dígitos ya usados; se pasa por valor, así que cada llamada
   recibe su propia copia. */
void Recursivo(int n, int m, struct Conjunto C)
{
    int i;   /* dígito que se prueba */
    for (i = 1; i <= 9; i++)
    {
        d[n] = i;
        if (!PerteneceConj(i, C) && Divisible(n))
        {
            if (n == m)
                EscribeSolucion(m);
            else
            {
                AnadeConj(i, &C);
                Recursivo(n + 1, m, C);
                BorraConj(i, &C);
            }
        }
    }
}

int main(void)   /* CAMBIO: antes void main() */
{
    int m;                 /* número de cifras pedido */
    struct Conjunto C;     /* dígitos usados */
    scanf("%d", &m);
    Cont = 0;
    VaciaConj(&C);
    Recursivo(1, m, C);
    printf(" total de orden m= %d             es    %d\n", m, Cont);
    return 0;
}
