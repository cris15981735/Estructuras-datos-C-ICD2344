/*
 * Problema 17.12 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 411-413
 *
 * Enunciado:
 *   Dado el grafo del ejercicio 17.11 encuentre un árbol de expansión de
 *   coste mínimo con el algoritmo de Kruscal.
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Las figuras de cada paso se resumen en texto.
 *
 * OBSERVACIÓN: el libro numera dos veces el "Paso 10": son dos alternativas
 *   de igual peso (K-L o Y-T, ambas 5). Tampoco muestra el rechazo de K-Y
 *   (2), que forma ciclo con R-K y R-Y.
 *
 * AÑADIDO: el árbol pesa 16, igual que con Prim en el 17.11; comprobado con
 *   el programa del problema 17.20.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * [Figuras, resumidas; grafo del problema 17.11:]
 * Paso 0: cada vértice es una componente
 * Paso 1: Elige R con J (1)
 * Paso 2: Elige R con W (1)
 * Paso 3: Elige R con K (1)
 * Paso 4: Elige R con Y (1)
 * Paso 5: Elige L con T (2)
 * Paso 6: Elige H con Z (2)
 * Paso 7: Elige H con J (3)
 * Paso 8: Elige Z con W y se rechaza, forma ciclo
 * Paso 9: Elige Z con J y se rechaza, forma ciclo
 * Paso 10: Elige K con L (5)
 * Paso 10: Elige Y con T (5)   [alternativa]
 */

int main(void)
{
    return 0;
}
