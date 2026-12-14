/*
 * Problema 5.13 (resuelto) - Capítulo 5, "Problemas de seguimiento"
 * Páginas 109-110
 *
 * Enunciado:
 *   Usando la estructura de montón máximo hacer un seguimiento para realizar
 *   la ordenación del vector siguente por el método del montón.
 *       4  12  27  9  2  18  48  8  7  10
 *
 * El libro no da código C para este problema: la solución es una traza con figuras de árboles y dos tablas.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: los árboles del seguimiento (construcción del montículo a partir del
 *   árbol inicial) son figuras y no se transcriben; ver páginas 109-110. Se
 *   transcriben las dos tablas, que contienen la misma información.
 *
 * OBSERVACIÓN: la tabla "Quitar la raíz y rehacer el montículo" trae dos
 *   erratas del libro (un "87" en la fila 3 y un "5" en la fila 5). Se
 *   transcriben tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * La creación del montículo también se puede representar:
 *
 *    1     4   12    27    27    27       27    27    27    27   27   27   27   27   27    27    27
 *    2    12    4     4     9     9        9     9     9     9    9    9    9    9    9     9     9
 *    3    27         12    12    12       12    12    12    12   12   12   12   12   12    12    12
 *    4     9                4     4        4     4     4     4    4    4    4    4    4     4     4
 *    5     2                               2     2     2     2    2    2    2    2    2     2     2
 *    6    18                                    12    12    12   12   12   12   12   12    12    12
 *    7    48                                                18   18   18   18   18   18    18    18
 *    8     8                                                           4    4    4    4     4     4
 *    9     7                                                                     7    7     7     7
 *   10    10                                                                          2     2     2
 *
 * Quitar la raíz y rehacer el montículo.
 *
 *  48      2   27   27     7    18   18     4    12    12    8   10   10    4    9    9    2     8     8    2    7    2    4    2    2
 *  10     10   10   10    10    10   10    10    10    10   10    2    9    9    4    8    8     2     4    4    4    4    2    4    4
 *  27     27    2   18    18     7   12    12     4     7    7    7   87    7    7    7    7     7     7    7    2    7    7    7    7
 *   8      8    8    8     8     8    8     8     8     8    8    8    8    8    8    4    4     4     2    8    8    8    8    8    8
 *   9      9    9    9     9     9    9     9     9     9    9    9    5    2    2    2    9     9     9    9    9    9    9    9    9
 *  12     12   12   12    12    12    7     7     7     4    4    4   10   10   10   10   10    10    10   10   10   10   10   10   10
 *  18     18   18    2     2     2    2     2     2     2   12   12   12   12   12   12   12    12    12   12   12   12   12   12   12
 *   4      4    4    4     4     4    4    18    18    18   18   18   18   18   18   18   18    18    18   18   18   18   18   18   18
 *   7      7    7    7    27    27   27    27    27    27   27   27   27   27   27   27   27    27    27   27   27   27   27   27   27
 *   2     48   48   48    48    48   48    48    48    48   48   48   48   48   48   48   48    48    48   48   48   48   48   48   48
 */

int main(void)
{
    return 0;
}
