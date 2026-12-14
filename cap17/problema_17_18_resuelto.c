/*
 * Problema 17.18 (resuelto) - Capítulo 17, "Problemas básicos"
 * Página 418
 *
 * Enunciado:
 *   Codificar el algoritmo de Ford-Fulkerson.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 418).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Los pasos del algoritmo de aumento de flujo son:
 *
 * 1. Parte de un flujo inicial, Fij= 0.
 * 2. Marcar el vértice origen s.
 * 3. Repetir hasta que sea marcado el vértice sumidero t, o bien no sea posible marcar más vertices.
 *   3.1. Si un vértice i está marcado, existe el arco (i,j) y es tal que (i,j) es arco incrementable marcar vértice j.
 *   3.2. Si un vérice i está marcado, existe el arco (j,i) y es tal que (j,i) es un arco reducible marcar el vértice j.
 * 4. Si ha sido marcado el vértice sumidero t, se tiene una cadena de aumento de flujo. Aumentar el flujo al máximo aumen-
 *    tando el flujo permitido por la cadena. Actualizar los flujos de cada arco con las unidades de aumento o disminución.
 *    Borrar todas las marcas. Volver al paso 2.
 * 5. Si no ha sido marcado el vértice t finalizar la aplicación del algoritmo, no es posible enviar más flujo desde s hata t.
 *
 * Se consideran S y T los vértices fuente y sumidero respectivamente. Cap es una Array que contiene la capacidad máxima que
 * admite cada uno de los arcos del grafo. F es un array que contendrá al final del programa el flujo total que circula a través
 * de los distintos arcos de la red. FjoTotal es el flujo total que circulará por la red del vértice fuente S al sumidero T. La codi-
 * ficación se estructura de la siguiente forma:
 *
 * • La función Imprime se encarga de escribir el flujo total de la red.
 * • La función Cadena, escribe una cadena de aumento de flujo del vértice S al vértice T. Para ello usa un array de predece-
 *   sores.
 * • La función alguno, encuentra un vértice que se encuentre en el array Finvia.
 * • La función Maxflujo codifica el algoritmo de Ford-Fulkerson. Precede es un array que indica a cada vértice el prede-
 *   cesor en una posible cadena de aumento de flujo. Mejora indica en cuanto puede mejorarse una cadena de aumento de
 *   flujo del vértice S . Finvia indica si un vértice es fin de una posible cadena incrementable de aumento de flujo. Adelante
 *   indica si el arco involucrado en la cadena, es de aumento o de disminución de lujo. Encadena indica si un vértice ya ha
 *   sido usado en alguna cadena de aumento de flujo.
 * • La función main lee las capacidades de los arcos de la red y llama a la función Maxflujo.
 *
 * Codificación (Se encuentra en la página Web del libro).
 */

int main(void)
{
    return 0;
}
