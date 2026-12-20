/*
 * Problema 8.10 (resuelto) - Capítulo 8, "Problemas avanzados"
 * Páginas 192-193
 *
 * Enunciado:
 *   Escribir un programa que lea dos números enteros, almacene la
 *   descomposición en factores primos de los dos números enteros en sendas
 *   listas simplemente enlazadas, guardando en cada nodo el Divisor y su
 *   número de veces. Posteriormente debe calcular el máximo común divisor y
 *   el mínimo común múltiplo de los dos números a partir de las dos listas
 *   anteriores.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 193),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * La estructura de datos para almacenar la factorización en factores primos es una lista enlazada ordenada crecientemente por
 * el campo divisor que contiene los campos Divisor y Veces. La función AnadeLista añade un nodo a la lista enlazada
 * que es apuntada a su último nodo por fc. Además de crear el nodo y poner los campos en él, se encarga de mover el pun-
 * tero fc.La función FactorizaNumero, recibe como parámetro un número entero y almacena en una lista enlazada la des-
 * composición en factores primos teniendo en cuenta que el único posible factor primo par es el dos y el resto son impares.
 *
 *  La función MaximoComunDivisor recibe la descomposición en factores primos de dos números y calcula el máximo común
 *  divisor de los números tomando los factores comunes con de menor exponente. La función MinimoComunMultimplo reci-
 *  be la descomposición en factores primos de dos números y calcula el mínimo común múltiplo de los números tomando los
 *  factores no comunes y comunes con el mayor exponente.
 *
 *  Codificación (se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

/* Nodo de la lista: un factor primo (Divisor) y su exponente (Veces).
   La lista queda ordenada de forma creciente por Divisor. */
typedef struct Nodo
{
    int Divisor;
    int Veces;
    struct Nodo *sig;
} Nodo;

/* Añade un nodo al final de la lista. *fc apunta al último nodo y *l a la
   cabeza; se pasan por dirección porque los dos pueden cambiar. */
void AnadeLista(Nodo **l, Nodo **fc, int Divisor, int Veces)
{
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (nuevo == NULL)
    {
        puts("Sin memoria");
        exit(1);
    }
    nuevo->Divisor = Divisor;
    nuevo->Veces = Veces;
    nuevo->sig = NULL;
    if (*l == NULL)            /* lista vacía: el nuevo es el primero */
        *l = nuevo;
    else
        (*fc)->sig = nuevo;
    *fc = nuevo;               /* fc pasa a apuntar al nuevo último */
}

/* Devuelve la lista con la descomposición en factores primos de n (n > 1).
   El único primo par es 2; después solo se prueban divisores impares. */
Nodo *FactorizaNumero(int n)
{
    Nodo *l = NULL, *fc = NULL;
    int d, veces;              /* divisor que se prueba y su exponente */
    veces = 0;
    while (n % 2 == 0)
    {
        n /= 2;
        veces++;
    }
    if (veces > 0)
        AnadeLista(&l, &fc, 2, veces);
    /* d * d <= n: si n no tiene divisor hasta su raíz, lo que queda es primo */
    for (d = 3; d <= n / d; d += 2)
    {
        veces = 0;
        while (n % d == 0)
        {
            n /= d;
            veces++;
        }
        if (veces > 0)
            AnadeLista(&l, &fc, d, veces);
    }
    if (n > 1)                 /* el resto es un primo mayor que la raíz */
        AnadeLista(&l, &fc, n, 1);
    return l;
}

/* Potencia entera b^e (e >= 0) */
static long Potencia(int b, int e)
{
    long r = 1;
    while (e-- > 0)
        r *= b;
    return r;
}

/* mcd: factores comunes con el menor exponente. Las dos listas están
   ordenadas, así que se recorren a la vez como en una mezcla. */
long MaximoComunDivisor(Nodo *a, Nodo *b)
{
    long mcd = 1;
    while (a != NULL && b != NULL)
    {
        if (a->Divisor < b->Divisor)
            a = a->sig;
        else if (a->Divisor > b->Divisor)
            b = b->sig;
        else                   /* factor común */
        {
            mcd *= Potencia(a->Divisor, a->Veces < b->Veces ? a->Veces : b->Veces);
            a = a->sig;
            b = b->sig;
        }
    }
    return mcd;
}

/* mcm: factores comunes y no comunes con el mayor exponente */
long MinimoComunMultiplo(Nodo *a, Nodo *b)
{
    long mcm = 1;
    while (a != NULL || b != NULL)
    {
        if (b == NULL || (a != NULL && a->Divisor < b->Divisor))
        {                      /* factor solo de a */
            mcm *= Potencia(a->Divisor, a->Veces);
            a = a->sig;
        }
        else if (a == NULL || b->Divisor < a->Divisor)
        {                      /* factor solo de b */
            mcm *= Potencia(b->Divisor, b->Veces);
            b = b->sig;
        }
        else                   /* común: el mayor exponente */
        {
            mcm *= Potencia(a->Divisor, a->Veces > b->Veces ? a->Veces : b->Veces);
            a = a->sig;
            b = b->sig;
        }
    }
    return mcm;
}

void EscribeLista(Nodo *l)
{
    for (; l != NULL; l = l->sig)
        printf(" %d^%d", l->Divisor, l->Veces);
    printf("\n");
}

void LiberaLista(Nodo *l)
{
    Nodo *aux;
    while (l != NULL)
    {
        aux = l->sig;
        free(l);
        l = aux;
    }
}

int main(void)
{
    int x, y;                  /* los dos números leídos */
    Nodo *lx, *ly;             /* sus factorizaciones */
    printf("Dos enteros mayores que 1: ");
    if (scanf("%d %d", &x, &y) != 2 || x < 2 || y < 2)
    {
        puts("Datos no válidos");
        return 1;
    }
    lx = FactorizaNumero(x);
    ly = FactorizaNumero(y);
    printf("%d =", x);
    EscribeLista(lx);
    printf("%d =", y);
    EscribeLista(ly);
    printf("mcd = %ld\nmcm = %ld\n", MaximoComunDivisor(lx, ly),
           MinimoComunMultiplo(lx, ly));
    LiberaLista(lx);
    LiberaLista(ly);
    return 0;
}
