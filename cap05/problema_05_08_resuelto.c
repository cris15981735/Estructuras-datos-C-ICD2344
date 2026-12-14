/*
 * Problema 5.8 (resuelto) - Capítulo 5, "Problemas de seguimiento"
 * Página 107
 *
 * Enunciado:
 *   Realizar un seguimiento del método de ordenación por selección para los
 *   datos de entrada; 3 7 9 9 0 8 9
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el libro tiene erratas en la traza: la primera fila de "datos
 *   desordenados" muestra 3 7 9 9 8 8 9 en vez de los datos del enunciado (3
 *   7 9 9 0 8 9), y la última fila termina en 0 en vez de 9. Se transcribe
 *   tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se realiza un seguimiento del método de ordenación por selección se observa que en cada iteración elige la posición del
 * elemento mayor y lo coloca en el lugar que le corresponde. Al escribir al final de cada iteración del bucle i los datos del
 * vector, se tiene los resultados que se presentan posteriormente (se han obtenido al ejecutar la función del Ejercicio Resuelto
 * 5.3 con la correspondiente modificación de escritura).
 *
 *   datos desordenados
 *         3       7       9       9        8       8       9
 *   comienza seleccion
 *        3      7         9       9       0        8       9
 *        3      7         8       9       0        9       9
 *        3      7         8       8       9        9       9
 *        3      7         0       8       9        9       9
 *        3      0         7       8       9        9       9
 *        0      3         7       8       9        9       9
 *
 *   datos ordenados
 *        0        3       7       8       9        9       0
 */

int main(void)
{
    return 0;
}
