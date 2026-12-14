/*
 * Problema 6.2 (resuelto) - Capítulo 6, "Problemas de seguimiento"
 * Páginas 130-131
 *
 * Enunciado:
 *   Describa paso a paso el proceso de ordenación del mismo archivo
 *   considerado en el problema 6.1 cuyos registros almacenan la siguiente
 *   información en el campo clave.
 *   F 3 31 14 42 10 15 8 13 63 18 50
 *   por el método de mezcla natural. Utilice también únicamente dos archivos
 *   auxiliares.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo y una traza.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: la última línea de la traza del libro (3 8 10 13 14 15 31 42
 *   18 50 63) no es la mezcla de la línea anterior; mezclar F1 = 3 14 31 42
 *   con F2 = 8 10 13 15 18 50 63 da 3 8 10 13 14 15 18 31 42 50 63. Se
 *   transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * El pseudocódigo correspondiente es:
 *
 * procedimiento ordmezclanatural(E cadena: nombrearch)
 * var
 *   entero: numerodesecuencias
 *   logico: ordenado
 * inicio
 *   ordenado ← falso
 *   mientras no ordenado hacer
 *     partir(nombrearch, 'archaux1', 'archaux2')
 *     numsec ← 0
 *     mezclar(nombrearch, 'archaux1', 'archaux2', numerodesecuencias)
 *     si numerodesecuencias <= 1 entonces
 *        ordenado ← verdad
 *     fin_si
 *   fin_mientras
 *   borrar('archaux1')
 *   borrar('archaux2')
 * fin_procedimiento
 *
 * El método consiste en aprovechar secuencias ordenadas que pudieran existir inicialmente en el archivo, obteniendo con ellas
 * particiones ordenadas de longitud variable sobre dos archivos auxiliares. A partir de estos ficheros auxiliares se construye
 * un nuevo fichero, mezclando los segmentos crecientes maximales de cada uno de ellos. El proceso se repetirá desde el prin-
 * cipio hasta conseguir la ordenación completa del archivo. Para el archivo F se observa que las secuencias ordenadas que
 * existen inicialmente son:
 *
 * F:   3      31         14 42         10        15           8        13        63     18    50
 *
 * y el proceso constaría de los siguientes pasos:
 *
 * F1   3       31    10     15    18        50                                        F2 14   42    8   13   63
 *
 * F:   3       14   31 42         8     10        13 15 18 50 63
 *
 * F1   3       14   31 42                    F2           8        10        13 15 18 50 63
 *
 * F:      3    8    10    13     14    15        31           42        18       50     63
 */

int main(void)
{
    return 0;
}
