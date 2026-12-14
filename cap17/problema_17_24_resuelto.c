/*
 * Problema 17.24 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 429-430
 *
 * Enunciado:
 *   En la figura siguiente se representa una porción de la red del metro de
 *   una ciudad imaginaria. Sabiendo que entre dos estaciones de la misma
 *   línea, el tiempo que se tarda, es de 5 minutos y que el tiempo de
 *   transbordo de una línea a otra es de 8 minutos, se pide:
 *   - Modelizar mediante un grafo dicha porción de plano. Realizar las
 *     declaraciones necesarias para representarlo en memoria.
 *   - Escribir un programa que calcule el tiempo mínimo entre cada par de
 *     estaciones de metro así como los recorridos correspondientes a dichos
 *     tiempo.
 *   [Figura: plano con las líneas a (a1 a a7), b (b1 a b4), c (c1 a c4) y d
 *   (d1 a d4). TODO: figura no transcrita (página 429).]
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 430).
 *
 * TODO: las dos figuras del plano (enunciado y modelización con las
 *   estaciones de transbordo duplicadas) no se transcriben: en el texto
 *   extraído solo se leen los nombres de las estaciones, sin las líneas que
 *   las unen.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * El problema que se presentea para modalizar el grafo es el de representación
 * de los transbordos entre líneas. Esto se resuelve representando cada estación
 * de transbordo en otras dos, con un arco que las una que será el tiempo de
 * transbordo (8 minutos), de la siguiente forma:
 *
 * [Figura: el mismo plano con las estaciones de transbordo desdobladas.
 * TODO: figura no transcrita (página 430).]
 *
 * - Para la codificación del algoritmo se usan las variables globales D[n][n]
 *   para la decodificación de los caminos Q[n][n], A[n][n] y almacenar la
 *   matriz de Floyd y los pesos de los arcos. La matriz V[n][n] almacena los
 *   nombres de las estaciones. Las funciones Floyd DecodificaCamino, y
 *   DecodificaCaminoRecursivamente, son el algoritmo de Floyd y la
 *   decodificación de los caminos tal y como se explica en teoría. La función
 *   Inicializa se encarga de inicializar la matriz D y las matrices A y V según
 *   el enunciado. La función EscribeTodoCaminos, se encarga de escribirlos.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

int main(void)
{
    return 0;
}
