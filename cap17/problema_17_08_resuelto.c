/*
 * Problema 17.8 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Página 407
 *
 * Enunciado:
 *   En la red del Ejercicio 17.7 los arcos representan actividades y el
 *   factor de peso representa el tiempo necesario para realizar dicha
 *   actividad (un Pert). Cada vértice v de la red representa el tiempo que
 *   tardan todas las actividades representadas por los arcos que terminan en
 *   v. El ejercicio consiste en asignar a cada vértice v de la red 17.7 el
 *   tiempo necesario para que todas las actividades que terminan en v se
 *   puedan realizar, este lo denominamos Tn(v).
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
 * Una forma de hallarlo es la siguiente: asignar tiempo 0 a los vértices sin predecesores; si a todos los predecesores de un vér-
 * tice v se les ha asignado tiempo, entonces Tn(v) es el máximo, para cada predecesor, de la suma del tiempo del predecesor
 * con el factor de peso del arco desde ese predecesor hasta v.
 *
 * Solución
 *
 * Aplicando el algoritmo indicado al grafo anterior se obtiene:
 * Nodos        1           2           3           4       5       6       7
 * Tn           0           2           5           3       12      9       15
 */

int main(void)
{
    return 0;
}
