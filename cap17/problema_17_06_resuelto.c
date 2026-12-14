/*
 * Problema 17.6 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 405-406
 *
 * Enunciado (enunciado reescrito):
 *   Aplicar el algoritmo de Kruskal al siguiente grafo:
 *   [Figura transcrita, grafo no dirigido con pesos:]
 *   1-2 (6), 1-3 (1), 1-4 (5), 2-3 (5), 3-4 (5), 2-5 (3), 3-5 (6),
 *   3-6 (4), 4-6 (2), 5-6 (6)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 405) se transcribe. La
 *   figura pone las dos etiquetas "6" junto a la arista 5-6; una corresponde
 *   a la arista 3-5.
 *
 * AÑADIDO: el árbol final pesa 1 + 2 + 3 + 4 + 5 = 15.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Al aplicar el algoritmo se originan los siguientes pasos
 *
 * [Figuras, resumidas; cada paso une dos componentes:]
 * Paso 0: componentes {1} {2} {3} {4} {5} {6}
 * Paso 1: arista 1-3 (1): {1,3} {2} {4} {5} {6}
 * Paso 2: arista 4-6 (2): {1,3} {4,6} {2} {5}
 * Paso 3: arista 2-5 (3): {1,3} {4,6} {2,5}
 * Paso 4: arista 3-6 (4): {1,3,4,6} {2,5}
 * Paso 5: arista 2-3 (5): {1,2,3,4,5,6}
 * Árbol de expansión: 1-3 (1), 4-6 (2), 2-5 (3), 3-6 (4), 2-3 (5)
 */

int main(void)
{
    return 0;
}
