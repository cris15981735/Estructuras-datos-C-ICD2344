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
 * El libro no da código C para este problema: la solución es solo el análisis; la codificación "se encuentra en la página web del libro".
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 193).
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

int main(void)
{
    return 0;
}
