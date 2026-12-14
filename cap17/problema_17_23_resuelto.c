/*
 * Problema 17.23 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 428-429
 *
 * Enunciado:
 *   Dado un grafo G dirigido y valorado positivamente con n vértice. Se pide
 *   realizar un programa recursivo que encuentre y
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 429).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Se implementa el grafo mediante un array de un número máximo de nodos de listas de adyacencia. La solución del proble-
 *  ma usa las funciones grafovacio, insertarenlista y creargrafo implementadas en el ejercicio 17.22. La función
 *  EncontrarCamino implementa la rcursividad de una forma sencilla: corta la recursividad cuando se encuentra una solución
 *
 * k=0, o cuando se está seguro de que no la hay k<0, y prueba con todos los sucesores de cada nodo en otro caso. La función
 * main se encarga de hacer las correspondientes llamadas.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

int main(void)
{
    return 0;
}
