/*
 * Problema 17.2 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 402-403
 *
 * Enunciado (enunciado reescrito):
 *   Aplicar el algoritmo de Dijkstra al siguiente grafo:
 *   [Figura transcrita, grafo dirigido con pesos:]
 *   1->2 (2), 1->3 (4), 2->3 (1), 2->4 (5), 3->4 (1), 3->5 (2),
 *   4->5 (1), 4->6 (2), 5->6 (5)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 402) se transcribe como
 *   lista de arcos con su peso entre paréntesis. ∝ = infinito.
 *
 * OBSERVACIÓN: en el paso 1 el libro pone D[4] = 6, pero por 2 es 2 + 5 = 7.
 *   En el paso 3, al añadir el vértice 4, D[6] debería pasar a 4 + 2 = 6 (el
 *   libro sigue con ∝ hasta el paso 4). Las distancias y predecesores
 *   finales sí son correctos (comprobado con Python). Se conserva la tabla
 *   del libro.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Al aplicar el algoritmo descrito en la teoría al grafo de la figura se tiene:
 * (La inicialización viene dada por el paso cero)
 *
 * Paso  C              S               D[1]  D[2]  D[3]  D[4]  D[5]  D[6]
 * 0     [2,3,4,5,6]    [1]             0     2     4     ∝     ∝     ∝
 * 1     [3,4,5,6]      [1,2]           0     2     3     6     ∝     ∝
 * 2     [4,5,6]        [1,2,3]         0     2     3     4     5     ∝
 * 3     [5,6]          [1,2,3,4]       0     2     3     4     5     ∝
 * 4     [6]            [1,2,3,4,5]     0     2     3     4     5     6
 * 5     []             [1,2,3,4,5,6]   0     2     3     4     5     6
 *
 * Al final del algoritmo el vector de predecesores P viene dado por:
 *
 * P[1]  P[2]  P[3]  P[4]  P[5]  P[6]
 * 0     1     2     3     3     4
 */

int main(void)
{
    return 0;
}
