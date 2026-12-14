/*
 * Problema 17.10 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Página 408
 *
 * Enunciado:
 *   Una ruta crítica de una red es un camino desde un vértice que no tiene
 *   predecesores hasta un vértice que no tiene sucesores, tal que para todo
 *   vértice v del camino se cumple que tn(v)=tl(v). Encontrar las rutas
 *   críticas de la red del ejercicio 17.7.
 *
 * El libro no da código C para este problema: la solución es una tabla de resultados.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * AÑADIDO: comprobado con el programa del problema 17.21 (nodos con Tn = Tl:
 *   1, 4, 5 y 7).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * De acuerdo con los dos ejercicios anteriores se tiene:
 *
 * Nodos           1         2               3       4       5    6           7
 * Tn              0         2               5       3       12   9           15
 * Nodos           1         2               3       4       5    6           7
 * Tl              0         6               6       3       12   10          15
 *
 * Por lo tanto sólo hay una ruta crítica, y viene dada por los nodos 1, 4, 5, 7
 */

int main(void)
{
    return 0;
}
