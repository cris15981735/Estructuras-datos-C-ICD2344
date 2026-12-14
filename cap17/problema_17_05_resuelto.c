/*
 * Problema 17.5 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 404-405
 *
 * Enunciado (enunciado reescrito):
 *   Aplique el algoritmo de Prim al siguiente grafo.
 *   [Figura transcrita, grafo no dirigido con pesos:]
 *   1-2 (1), 1-5 (2), 1-3 (4), 1-4 (6), 2-5 (2), 2-3 (3), 5-3 (2),
 *   5-4 (4), 4-3 (5)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 404) se transcribe como
 *   lista de aristas con su peso.
 *
 * AÑADIDO: el árbol final pesa 1 + 2 + 2 + 4 = 9. En el paso 2 hay empate
 *   entre 1-5 y 2-5 (peso 2); el libro elige 2-5.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Los sucesivos pasos del algoritmo comenzando por el vértice 1 son:
 *
 * [Figuras, resumidas:]
 * Paso 0: árbol = {1}
 * Paso 1: se añade la arista 1-2 (1)
 * Paso 2: se añade la arista 2-5 (2)
 * Paso 3: se añade la arista 5-3 (2)
 * Paso 4: se añade la arista 5-4 (4)
 * Árbol de expansión: 1-2 (1), 2-5 (2), 5-3 (2), 5-4 (4)
 */

int main(void)
{
    return 0;
}
