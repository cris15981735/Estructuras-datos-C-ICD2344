/*
 * Problema 17.9 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 407-408
 *
 * Enunciado:
 *   Tomando de nuevo la red del Ejercicio 17.7 y teniendo en cuenta el
 *   tiempo de cada vértice Tn(v) calculado en el ejercicio 17.8, ahora se
 *   quiere calcular el tiempo límite en que todas las actividades que
 *   terminan en el vértice v pueden ser completadas sin atrasar la
 *   terminación de todas las actividades, a este tiempo lo llamamos tl(v).
 *
 * El libro no da código C para este problema: la solución es una tabla de resultados.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * AÑADIDO: comprobado a mano y con el programa del problema 17.21.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Un algoritmo conocido para resolver el problema es el siguiente: asignar tn(v) a todos los vértices v sin sucesores. Si todos
 * los sucesores de un vértice v tienen tiempo asignado, entonces tl(v) es el mínimo de entre todos los sucesores de la diferen-
 * cia entre el tiempo asignado al sucesor, tl(v'), y el factor de peso desde v hasta el sucesor v'.
 *
 * Solución
 *
 * Si se aplica el algoritmo indicado al grafo se tiene:
 *
 * Nodos           1         2               3       4       5    6           7
 * Tl              0         6               6       3       12   10          15
 */

int main(void)
{
    return 0;
}
