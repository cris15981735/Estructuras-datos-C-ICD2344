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
 * Los árboles del seguimiento (página 109) se transcriben como arrays: un
 *   montículo es un árbol binario completo guardado por niveles, así que el
 *   array (posición 1 = raíz, hijos de i en 2i y 2i+1) describe el árbol.
 *
 * OBSERVACIÓN: en el segundo árbol de la página 109 el libro imprime un "1"
 *   donde debería ir el 4, y en el séptimo vuelve a dibujar 18 y 48 bajo el
 *   27 (deberían ser 12 y 18). Se transcriben tal cual.
 *
 * OBSERVACIÓN: la tabla "Quitar la raíz y rehacer el montículo" trae dos
 *   erratas del libro (un "87" en la fila 3 y un "5" en la fila 5). Se
 *   transcriben tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Seguimiento
 *
 * Se puede considerar que es la implementación del siguiente árbol.
 * Para construir el montículo:
 *
 * Desde el 2º (i = 2) hasta n vamos cogiendo cada elemento del array y le
 * preguntamos por su padre, que estará en (i / 2), si fuera mayor que el
 * padre lo intercambiamos y subimos, de padre en padre, hacia arriba hasta
 * que no haga falta intercambiar más o se termine el array por arriba.
 *
 * [Figuras de la página 109, transcritas como arrays por niveles. Entre
 *  paréntesis, el intercambio que marca la flecha de cada figura.]
 *
 *   Árbol inicial:  4 12 27  9  2 18 48  8  7 10
 *   1:             12  4 27  9  2 18 48  8  7 10   (12 <-> 4)
 *   2:             27  1 12  9  2 18 48  8  7 10   (27 <-> 12)
 *   3:             27  9 12  4  2 18 48  8  7 10   (9 <-> 4)
 *   4:             27  9 18  4  2 12 48  8  7 10   (18 <-> 12)
 *   5:             27  9 48  4  2 12 18  8  7 10   (48 <-> 18)
 *   6:             48  9 27  4  2 12 18  8  7 10   (48 <-> 27)
 *   7:             48  9 27  8  2 18 48  4  7 10   (8 <-> 4)
 *   8:             48  9 27  8 10 12 18  4  7  2   (10 <-> 2)
 *   9:             48 10 27  8  9 12 18  4  7  2   (10 <-> 9)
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
