/*
 * Problema 16.10 (resuelto) - Capítulo 16, "Problemas resueltos básicos"
 * Páginas 388-389
 *
 * Enunciado:
 *   Escribir una función que reciba como parámetro la matriz de adyacencia
 *   de un grafo y devuelva el número de caminos de longitud k que hay entre
 *   cualquier par de vértices.
 *
 * El libro no da código C para este problema: la solución es solo el enunciado (y el análisis si lo hay); la solución está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: solución no incluida en el libro impreso; está en la página web del
 *   libro (página 389).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Para resolver el problema basta con calcular la matriz A^k, ya que esta matriz como se sabe (véase la teoría) contiene el resul-
 * tado pedido, siempre y cuando la matriz A de adyacencia tenga como valores 1 si están conectados los vértices correspon-
 * dientes con un arco y cero si no lo están. La función ProductoK_esimo devuelve en Ak la matriz que contiene el número de
 * caminos de longitud k entre cualquier par de vértices.
 *
 * Codificación (Se encuentra en la página Web)
 */

int main(void)
{
    return 0;
}
