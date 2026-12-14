/*
 * Problema 6.3 (resuelto) - Capítulo 6, "Problemas de seguimiento"
 * Páginas 131-133
 *
 * Enunciado:
 *   Explicar paso a paso el proceso de ordenación por mezcla polifásica de
 *   un archivo cuyos registros almacenan la siguiente información en el
 *   campo clave
 *   F: 3 30 14 42 10 15 8 13 63 18 50 12 34 4 46 54 20 31 52
 *   El número de archivos auxiliares debe ser tres.
 *
 * El libro no da código C para este problema: la solución es un algoritmo en pseudocódigo y una traza.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * El algoritmo correspondiente puede expresarse en la siguiente forma:
 *
 * procedimiento ordpolifásica(E cadena: nombrearch)
 *
 * inicio
 *             <Asignar nombre externo a los n archivos auxiliares>
 *             <Hasta que se agote el archivo de origen, distribuir sus secuencias entre los n-1 primeros
 *             archivos auxiliares efectuando cálculos progresivos del número de secuencias a colocar en
 *
 *       cada uno de ellos. Cuando se agote el archivo origen simular que las secuencias colocadas en
 *       cada archivo fueron todas las calculadas y consider las que pudieran faltar como secuencias
 *       ficticias>
 *       repetir
 *            <Mezclar sobre el archivo de salida tantas secuencias de los archivos de entrada como
 *            secuencias teóricas, reales o ficticias, tiene el archivo de entrada que precede a dicho
 *            archivo de salida>
 *            <Rotar la finalidad de los archivos de forma que:
 *               (a) El último de entrada, el precedente al de salida que se ha quedado sin
 *               secuencias, pasa a ser el de salida.
 *              (b) El anterior archivo de salida pasa a ser considerado como archivo de entrada. El
 *              proceso se considera circular y, por tanto, al primer archivo auxiliar le precede
 *               el último>
 *       hasta que <no haya secuencias para mezclar>
 * fin_procedimiento
 *
 * Para determinar el número de secuencias a colocar en cada archivo el cálculo a efectuar es:
 *
 *      NIVEL       F1         F2            F3           Total secuencias colocadas
 *        1          1          1            0                        2
 *        2          2          1            0                        3
 *        3          3          2            0                        5
 *        4          5          3            0                        8
 *
 * Los cálculos se efectúan hasta que se agota el archivo original. Como el archivo inicial tiene 8 secuencias crecientes orde-
 * nadas se colocan 5 en el archivo F1 y 3 en el archivo F2 y el archivo F3 se considera de salida.
 *
 * F1   3   30   10 15     8 13 63      12        34 20    31   52
 *
 * F2 14     42 18 50      4 46 54
 *
 * F3
 *
 * Se mezclan 3 secuencias de F1 y F2 y se escriben en F3
 *
 * F1 12     34 20 31 52
 *
 * F2
 *
 * F3 3 14 30 42 10 15 18 50              4 8 13 46 54 63
 *
 * El archivo F2 es ahora el de salida y se mezclan dos secuencias de F3 y F1 y se escriben en F2
 *
 * F1
 *
 * F2 3 12 14 30 34 42 10 15 18 20 31 50 52
 *
 * F3 4 8 13 46 54 63
 *
 * El archivo F1 es ahora el de salida y se mezcla una secuencia de F3 con otra de F2 y se escriben en F1
 *
 * F1   3 4 8 12 13 14 30 34 42 46 54                      63
 *
 * F2    10 15 18 20 31 50 52
 *
 * F3
 *
 * El archivo de salida vuelve a ser F3 y se mezcla la secuencia existente en F1 con la que hay en F2.
 *
 * F1
 *
 * F2
 *
 * F3    3 4 8 12 13 14 15 18 20 30 31 42 46 50 52 54 63
 */

int main(void)
{
    return 0;
}
