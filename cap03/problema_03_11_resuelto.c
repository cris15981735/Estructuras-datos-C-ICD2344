/*
 * Problema 3.11 (resuelto) - Capítulo 3, "Problemas avanzados"
 * Páginas 53-54
 *
 * Enunciado:
 *   Escribir una función C que reciba como parámetro un número en base 10 en
 *   una variable entera y una nueva base entre 2 y 16, y devuelva el numero
 *   escrito en la nueva base como cadena de caracteres.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void).
 * Correcciones:
 *   - Faltaba la coma entre '9' y 'A' en caracteresbase (error de sintaxis).
 * OBSERVACIÓN: con numero = 0 devuelve la cadena vacía, no "0".
 */
#include <stdio.h>

void cambio(long int numero, int base, char salida[]);

int main(void)   /* CAMBIO: antes void main(void) */
{
    char salida[10];   /* resultado como texto */
    cambio(1004, 14, salida);
    puts(salida);      /* el libro indica: 51A */
    return 0;
}

/* Escribe en salida el valor de numero en la base indicada (2..16). */
void cambio(long int numero, int base, char salida[])
{
    /* caracteresbase[d] es el símbolo del dígito d (10 -> 'A', etc.) */
    char caracteresbase[17] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                               'A', 'B', 'C', 'D', 'E', 'F', '\0'}; /* CORRECCIÓN: coma */
    int i = 0;          /* cantidad de dígitos obtenidos; luego índice */
    int n;              /* posición del último dígito */
    int auxiliar[20];   /* dígitos en orden inverso (unidades primero) */

    /* Divisiones sucesivas: cada resto es un dígito, de menor a mayor peso. */
    while (numero != 0)
    {
        auxiliar[i] = numero % base;
        numero /= base;
        i++;
    }
    i--;
    n = i;
    /* Se copian al revés para que el dígito de mayor peso quede primero. */
    for (; i >= 0; i--)
        salida[n - i] = caracteresbase[auxiliar[i]];
    n++;
    salida[n] = '\0';
}
