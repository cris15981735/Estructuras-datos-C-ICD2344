/*
 * Problema 17.11 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 408-411
 *
 * Enunciado (enunciado reescrito):
 *   Dado el grafo de la figura siguiente, encontrar un árbol de expansión de
 *   coste mínimo mediante el algoritmo de Prim.
 *   [Figura transcrita, grafo no dirigido con pesos:]
 *   H-J (3), H-Z (2), Z-J (4), Z-W (4), J-R (1), W-R (1), R-K (1), R-Y (1),
 *   K-Y (2), K-L (5), K-T (6), Y-T (5), L-T (2)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 408) se transcribe.
 *
 * OBSERVACIÓN: la figura del enunciado no rotula el peso de la arista H-J;
 *   la solución usa 3. En el paso 1 el libro escribe "Elige vértice" sin
 *   nombre; por la figura es Z.
 *
 * AÑADIDO: el árbol pesa 2 + 3 + 1 + 1 + 1 + 1 + 5 + 2 = 16.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Si se aplica el algoritmo de Prim en los sucesivos pasos se tiene:
 *
 * [Figuras, resumidas; se parte del vértice H:]
 * Paso 0: árbol = {H}
 * Paso 1: Elige vértice (Z), arista H-Z (2)
 * Paso 2: Elige vértice J, arista H-J (3)
 * Paso 3: Elige vértice R, arista J-R (1)
 * Paso 4: Elige vértice W, arista R-W (1)
 * Paso 5: Elige vértice K, arista R-K (1)
 * Paso 6: Elige vértice Y, arista R-Y (1)
 * Paso 7: Elige vértice L, arista K-L (5)
 *    (Paso 7': Elige vértice T, arista Y-T (5), alternativa de igual peso)
 * Paso 8: Elige vértice T, arista L-T (2)
 *    (Paso 8': Elige vértice L, arista T-L (2), tras el paso 7')
 * Árbol de expansión: H-Z, H-J, J-R, R-W, R-K, R-Y, K-L (o Y-T), L-T
 */

int main(void)
{
    return 0;
}
