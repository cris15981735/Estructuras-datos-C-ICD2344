/*
 * Problema 17.1 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Página 402
 *
 * Enunciado (enunciado reescrito):
 *   Aplicar el algoritmo de Warshall al grafo de la figura adjunta:
 *   [Figura transcrita, grafo dirigido:]
 *   2->1, 2->3, 3->1, 3->4, 1->4, 4->3
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 402) se transcribe como
 *   lista de arcos.
 *
 * AÑADIDO (comprobado con Python): aplicando Warshall se obtienen
 *   exactamente las matrices del libro.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se realiza un seguimiento del algoritmo descrito en la teoría se obtiene en
 * los sucesivos pasos las siguientes matrices. La solución de Warshall viene dada
 * por la matriz del paso 4.
 *
 * Inicialización:   Paso 1        Paso 2        Paso 3        Paso 4
 * F F F T           F F F T       F F F T       F F F T       T F T T
 * T F T F           T F T T       T F T T       T F T T       T F T T
 * T F F T           T F F T       T F F T       T F F T       T F T T
 * F F T F           F F T F       F F T F       T F T T       T F T T
 */

int main(void)
{
    return 0;
}
