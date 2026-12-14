/*
 * Problema 17.25 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Página 430
 *
 * Enunciado:
 *   Se quiere almacenar en un grafo los pueblos de una determinada comarca y
 *   la red de carreteras que los unen. Codificar un programa que cumpla este
 *   propósito y que determine el pueblo más alejado y el más cercano de la
 *   capital de la región así como una decodificación de los caminos.
 *
 * El libro no da código C para este problema: la solución es solo un análisis en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el libro no da código para este problema ni remite a la
 *   página web; solo el análisis. Un posible camino es el Dijkstra del
 *   problema 17.16.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Para resolver el problema, basta con calcular la distancia mínina de la capital a todos los pueblos, mediante el algoritmo de
 * Dijkstra. El pueblo más cercano será el primer pueblo que "se coma" el algoritmo voraz de Dijkstra y el más alejado será el
 * último que "se coma" el citado algoritmo.
 */

int main(void)
{
    return 0;
}
