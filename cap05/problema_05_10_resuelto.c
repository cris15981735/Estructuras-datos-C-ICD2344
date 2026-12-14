/*
 * Problema 5.10 (resuelto) - Capítulo 5, "Problemas de seguimiento"
 * Páginas 107-108
 *
 * Enunciado:
 *   Realizar un seguimiento del método de ordenación por Inserción lineal
 *   para los datos de entrada: 7, 4, 13, 11, 3, 2, 7, 9
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el enunciado da 8 datos (7, 4, 13, 11, 3, 2, 7, 9) pero las
 *   primeras filas de la traza del libro muestran solo 7 columnas (falta el
 *   9). Se transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se realiza un seguimiento del método de ordenación de Inserciónlineal codificado en el Ejercicio Resuelto 5.5 y se
 * escibe el contenido del vector al final del bucle controlado por la variable i, se obtiene los resultados:
 *
 *  datos desordenados
 *             7       4        13        11         3        2    7
 *  comienza Insercionlineal
 *         4      7     13                11         3        2    7
 *         4      7     13                11         3        2    7
 *         4      7     11                13         3        2    7
 *         3      4      7                11        13        2    7
 *         2      3      4                 7        11       13    7
 *         2      3      4                 7         7       11   13
 *         2      3      4                 7         7        9   11
 *
 *  datos ordenados
 *
 *             2       3        4         7         7        9    11
 */

int main(void)
{
    return 0;
}
