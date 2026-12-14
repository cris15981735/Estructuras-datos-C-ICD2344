/*
 * Problema 5.12 (resuelto) - Capítulo 5, "Problemas de seguimiento"
 * Páginas 108-109
 *
 * Enunciado:
 *   Realizar un seguimiento del método de ordenación Shell para los datos de
 *   entrada: 5, 4, 0, 14, 8, 1, 2, 3.
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el texto dice dos veces "En la tercera línea"; la segunda se
 *   refiere a la cuarta línea (salto 1). Se transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Al realizar un seguimiento del método de ordenación Shell codificado en el Ejercicio Resuelto 5.7 y si se escribe el contenido
 * del vector al final del bucle controlado por la variable j cuando la variable ordenado está a false, se obtiene los resultados que
 * se presentan. Se observa que en la primera línea de ejecución, después de comienzae Shell el salto vale 4. En la segunda línea
 * el salto vale 2. En la tercera línea el salto sigue valiendo 2. En la tercera línea el salto vale 1 y el vector queda ordenado.
 *
 *   datos desordenados
 *          5       4       0         14         8        1    2    3
 *   comienza Shell
 *         5     1          0         3         8         4    2   14
 *         0     1          5         3         2         4    8   14
 *         0     1          2         3         5         4    8   14
 *         0     1          2         3         4         5    8   14
 *
 *   datos ordenados
 *         0        1       2         3         4         5    8   14
 */

int main(void)
{
    return 0;
}
