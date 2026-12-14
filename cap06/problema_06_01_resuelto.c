/*
 * Problema 6.1 (resuelto) - Capítulo 6, "Problemas de seguimiento"
 * Páginas 129-130
 *
 * Enunciado:
 *   Explicar paso a paso el proceso de ordenación por mezcla directa de un
 *   archivo cuyos registros almacenan la siguiente información en el campo
 *   clave.
 *   F: 3 31 14 42 10 15 8 13 63 18 50
 *   El número de archivos auxiliares que se utilizan en este proceso de
 *   ordenación debe ser dos.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo y una traza.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: en "Partición en secuencias de longitud 2" el libro pone 14
 *   en F1 donde corresponde 31 (F1 debe ser 3 31 10 15 18 63). Se transcribe
 *   tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Este método de ordenación se basa en realizar una partición en secuencias con longitud fija de los registros y mezclar luego
 * los registros en esa secuencia. El pseudocódigo que representa el método es:
 *
 * procedimiento ordmezcladirecta(E cadena: nombrearch)
 * var
 *   entero: long, lgtud
 * inicio
 *   // calcularlong(nombrearch) es una función definida por el usuario que
 *   // devuelve el número de registros del archivo original
 *   long ← calcularlong(nombrearch)
 *   lgtud ← 1
 *   mientras lgtud < long hacer
 *
 *     partir(nombrearch, 'archaux1', 'archaux2', lgtud)
 *     mezclar('archaux1', 'archaux2', nombrearch, lgtud)
 *     lgtud ← lgtud*2
 *   fin_mientras
 *   borrar('archaux1')
 *   borrar('archaux2')
 * fin_procedimiento
 *
 * Partición en secuencias de longitud 1
 *
 * F1   3   14      10    8    63    50                         F2    31       42    15    13   18
 *
 * Fusión de secuencias de longitud 1
 *
 * F    3   31      14    42    10    15    8    13   18   63    50
 *
 * Partición en secuencias de longitud 2
 *
 * F1   3   14      10    15    18    63                        F2        14    42    8    13   50
 *
 * Fusión de secuencias de longitud 2
 *
 * F    3   14      31    42    8    10    13    15   18   50    63
 *
 * Partición en secuencias de longitud 4
 *
 * F1   3   14      31    42    18    50    63                  F2        8    10    13    15
 *
 * Fusión de secuencias de longitud 4
 *
 * F    3   8      10    13    14    15    31    42   18   50    63
 *
 * Partición en secuencias de longitud 8
 *
 * F1   3   8      10    13    14    15    31    42             F2        18    50    63
 *
 * Fusión de secuencias de longitud 8
 *
 * F    3   8      10    13    14    15    18    31   42   50    63
 *
 * El proceso termina cuando la longitud de las secuencias es mayor o igual que el número de registros del archivo original.
 */

int main(void)
{
    return 0;
}
