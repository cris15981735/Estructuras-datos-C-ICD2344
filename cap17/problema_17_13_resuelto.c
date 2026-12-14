/*
 * Problema 17.13 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 413-414
 *
 * Enunciado (enunciado reescrito):
 *   En el grafo dirigido con factor de peso de la figura siguiente:
 *   [Figura transcrita:]
 *   A->C (6), A->H (11), C->B (5), C->F (12), D->C (4), D->F (6),
 *   D->A (8), D->B (10), B->E (3), E->F (6), H->E (5), H->D (9)
 *   Encuentrar el camino más corto desde el vértice A a todos los demás
 *   vértices del grafo usando el algoritmo de Dijkstra.
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el grafo de la figura (página 413) se transcribe. La
 *   figura del enunciado rotula B como "R", E como una segunda "F" y escribe
 *   "1O" (con la letra O) por 10; se usan los nombres de la solución.
 *
 * OBSERVACIÓN: el libro da F = 20 (por E: 14 + 6), pero el arco C->F de peso
 *   12 da 6 + 12 = 18, que es menor (comprobado con Python). El resto de
 *   distancias es correcto. Se conserva la tabla del libro.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * [Figuras, resumidas:]
 * Paso 0: desde A: C = 6, H = 11
 * Paso 1: Elige C (6): B = 6 + 5 = 11
 * Paso 2: Elige B (11): E = 11 + 3 = 14
 * Paso 3: Elige H (11): D = 11 + 9 = 20
 * Paso 4: Elige E (14): F = 14 + 6 = 20
 * Paso 5: Elige D (20)
 * Paso 6: Elige F (20)
 * Árbol de caminos: A->C, C->B, B->E, E->F, A->H, H->D
 *    (6 = 0 + 6, 11 = 6 + 5, 14 = 11 + 3, 20 = 14 + 6, 11 = 0 + 11, 20 = 11 + 9)
 *
 * Aplicando el algoritmo de Dijkstra se tiene:
 *
 * Distancia desde A a cada uno de los vértices
 *
 * A   B    C   D    E    F    H
 * 0   11   6   20   14   20   11
 */

int main(void)
{
    return 0;
}
