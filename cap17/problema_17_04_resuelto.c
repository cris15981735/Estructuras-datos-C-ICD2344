/*
 * Problema 17.4 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 403-404
 *
 * Enunciado (enunciado reescrito):
 *   Aplicar el algoritmo de Ford_Fulkerson al siguiente grafo.
 *   [Figura transcrita, red con (flujo,capacidad) en cada arco:]
 *   s->1 (0,2), s->2 (0,8), s->3 (0,3), 1->2 (0,7), 1->t (0,2),
 *   2->3 (0,2), 3->t (0,5)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: la red de la figura (página 403) se transcribe; cada
 *   arco lleva (flujo, capacidad).
 *
 * OBSERVACIÓN: en el último paso la cadena s->2->1->t recorre el arco (1,2)
 *   hacia atrás, no el "(1,3)" que dice el libro; y en la figura final s->2
 *   debería llevar flujo 2, (2,8), no (0,8). Flujo máximo 7, que coincide
 *   con la capacidad del corte formado por los arcos 1->t y 3->t (2 + 5).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Aplicando el algoritmo al grafo, los sucesivos pasos son
 *
 * [Figura] Cadena s -> 3 -> t.
 * Se añaden 3 unidades de flujo utilizando solamente arco hacia adelante.
 * Flujos: s->3 (3,3), 3->t (3,5); el resto sigue a 0.
 *
 * [Figura] Cadena s -> 1 -> 2 -> 3 -> t.
 * Se añaden 2 unidades de flujo utilizando solamente arcos hacia delante.
 * Flujos: s->1 (2,2), 1->2 (2,7), 2->3 (2,2), 3->t (5,5), s->3 (3,3).
 *
 * [Figura] Cadena s -> 2 -> 1 -> t.
 * Se añaden 2 unidades de flujo utilizando el arco hacia atrás (1,3).
 * Se obtiene un flujo máximo de 7.
 * Flujos de la figura: s->1 (2,2), s->2 (0,8), s->3 (3,3), 1->2 (0,7),
 * 1->t (2,2), 2->3 (2,2), 3->t (5,5).
 */

int main(void)
{
    return 0;
}
