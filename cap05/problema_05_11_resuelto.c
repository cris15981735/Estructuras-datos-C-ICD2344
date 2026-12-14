/*
 * Problema 5.11 (resuelto) - Capítulo 5, "Problemas de seguimiento"
 * Página 108
 *
 * Enunciado:
 *   Realizar un seguimiento del método de ordenación por inserción binaria
 *   para los datos de entrada: 2, 7, 14 ,3, 14, 13, 9, 1
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se realiza un seguimiento del método de ordenación de inserción binaria codificado en el Ejercicio Resuelto 5.6 y se escri-
 * be el contenido del vector al final del bucle controlado por la variable i, se obtiene los resultados.
 *
 *   datos desordenados
 *          2       7       14         3        14    13       9    1
 *   comienza Insercion Binaria
 *         2     7     14     3                 14    13       9    1
 *         2     7     14     3                 14    13       9    1
 *         2     3      7    14                 14    13       9    1
 *         2     3      7    14                 14    13       9    1
 *         2     3      7    13                 14    14       9    1
 *         2     3      7     9                 13    14      14    1
 *         1     2      3     7                  9    13      14   14
 *
 *   datos ordenados
 *
 *          1       2       3         7         9     13      14   14
 */

int main(void)
{
    return 0;
}
