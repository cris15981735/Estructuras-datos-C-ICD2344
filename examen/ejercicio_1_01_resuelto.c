/*
 * Ejercicio de examen 1.1 (resuelto) - "Ejercicios de examen" (final del libro)
 * Página 433
 *
 * Enunciado:
 *   Escribir un algoritmo que triangule una matriz cuadrada y hallar su
 *   determinante. En las matrices cuadradas el valor del determinante
 *   coincide con el producto de los elementos de la diagonal de la matriz
 *   triangulada, multiplicado por -1 tantas veces como hayamos intercambiado
 *   filas al triangular la matriz.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 433).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * El proceso de triangulación y cálculo del determinante tiene las siguientes operaciones:
 *
 * • Inicializar signo a 1
 * • Desde k igual a 0 hasta n-2 hacer:
 *   a) Localizar entre las filas, desde k a n-1, aquella donde se encuentra el pivote, que será el elemento mayor existente en la
 *      columna k.
 *   b) Si la fila k no es la que tiene el mayor elemento en la columna k, intercambiar las filas. Cuando se intercambia se mul-
 *      tiplica por -1 el valor de la variable signo.
 *   c) Utilizar el pivote para convertir en cero los elementos situados por debajo en esa misma columna. El determinante de
 *      una matriz no cambia si se sustituye una fila por esa misma fila a la que se suma otra de las filas multiplicada por un
 *      factor cualquiera.
 * • Asignar al determinante el valor de signo por el producto de los elementos de la diagonal de la matriz triangulada.
 *
 * Codificación (Se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
