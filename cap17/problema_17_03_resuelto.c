/*
 * Problema 17.3 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Página 403
 *
 * Enunciado (enunciado reescrito):
 *   Aplicar el algoritmo de Floyd al siguiente grafo.
 *   [Figura transcrita, grafo dirigido con pesos (según la matriz inicial):]
 *   1->1 (7, lazo), 1->2 (5), 2->1 (7), 2->4 (2), 3->2 (3), 4->1 (4), 4->3 (1)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 403) se transcribe
 *   según la matriz de inicialización del libro (la figura no rotula el peso
 *   del lazo). ∝ = infinito. Las tablas se copian de la figura, porque el
 *   texto extraído está desordenado.
 *
 * OBSERVACIÓN (comprobado con Python y con el programa del problema 17.17):
 *   en el paso 3 la fila 4 debe ser 4 4 1 6 (D[4][2] = 1 + 3 = 4; el libro
 *   pone 1), y en el paso 4 la fila 2 debe ser 6 6 3 2 (D[2][1] = 2 + 4 = 6
 *   pasando por 4; el libro pone 7), con P[2][1] = 4. Se conserva la tabla
 *   del libro.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se aplica el algoritmo de Floyd descrito en la teoría la matriz D se va
 * modificando en los sucesivos pasos tal y como se indica posteriormente. La
 * matriz de predecesores final es la dada.
 *
 * Matriz D
 * Inicialización:  Paso 1        Paso 2        Paso 3        Paso 4
 * 7 5 ∝ ∝          7 5  ∝ ∝      7  5  ∝ 7     7  5  ∝ 7     7 5 8 7
 * 7 ∝ ∝ 2          7 12 ∝ 2      7  12 ∝ 2     7  12 ∝ 2     7 6 3 2
 * ∝ 3 ∝ ∝          ∝ 3  ∝ ∝      10 3  ∝ 5     10 3  ∝ 5     9 3 6 5
 * 4 ∝ 1 ∝          4 9  1 ∝      4  9  1 11    4  1  1 6     4 4 1 6
 *
 * Matriz final de predecesores P
 * 0 0 4 2
 * 0 4 4 0
 * 4 0 4 2
 * 0 3 0 3
 */

int main(void)
{
    return 0;
}
