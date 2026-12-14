/*
 * Problema 14.9 (resuelto) - Capítulo 14, "Problemas básicos"
 * Páginas 333-335
 *
 * Enunciado:
 *   Escribir un pseudocódigo que describa el proceso de inserción de un
 *   elemento en un árbol AVL.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * procedimiento insertar(E/S arbol: a; E <tipo_info_nodo>: e; E/S logico: sw)
 *   inicio
 *     si a = nulo entonces
 *        a ← construir(nulo, e, nulo)
 *        a↑.Fe ← 0
 *        sw ← verdad               / * inicialmente se considera que el subárbol ha crecido* /
 *     si_no
 *        si a↑.info > e entonces
 *          insertar(a↑.izq, e, sw)
 *          si sw entonces
 *            actualizarizq(a, sw)
 *          fin_si
 *        si_no
 *          si a^.info < e entonces
 *            insertar(a↑.der, e, sw)
 *            si sw entonces
 *               actualizarder(a, sw)
 *            fin_si
 *          si_no
 *            sw ← falso
 *          fin_si
 *        fin_si
 *     fin_si
 *   fin_procedimiento
 *
 * arbol: funcion construir(E arbol: a; E <tipo_info_nodo>: e; E arbol: b)
 *   var
 *     arbol: nuevo
 *   inicio
 *     reservar(nuevo)
 *     nuevo↑.info ← e
 *     nuevo↑.izq ← a
 *     nuevo↑.der ← b
 *     devolver(nuevo)
 *   fin_funcion
 *
 * procedimiento actualizarizq(E/S arbol: a; E/S logico: sw)
 *   inicio
 *     según_sea a↑.Fe hacer
 *        1: a↑.Fe ← 0
 *            sw ← falso
 *        0: a↑.Fe ← -1
 *       -1: si a↑.izq↑.Fe = -1 entonces
 *              rotacioniisimple(a)
 *            si_no
 *              rotacioniddoble(a)
 *
 *            fin_si
 *            sw ← falso
 *     fin_segun
 *   fin_procedimiento
 *
 * procedimiento rotacioniisimple(E/S arbol: a)
 *   var
 *     arbol: p
 *   inicio
 *     p ← a↑.izq
 *     a↑.izq ← p↑.der
 *     p↑.der ← a
 *     p↑.Fe ← 0
 *     a↑.Fe ← 0
 *     a ← p
 *   fin_procedimiento
 *
 * procedure rotacioniddoble(E/S arbol: a)
 *   var
 *     arbol: p1, p2
 *   inicio
 *     p1 ← a↑.izq
 *     p2 ← p1↑.der
 *     p1↑.der ← p2↑.izq
 *     p2↑.izq ← p1
 *     a↑.izq ← p2↑.der
 *     p2↑.der ← a
 *     si p2↑.Fe = 1 entonces
 *        p1↑.Fe ← - 1
 *     si_no
 *        p1↑.Fe ← 0
 *     fin_si
 *     si p2↑.Fe = -1 entonces
 *        a↑.Fe ← 1
 *     si_no
 *        a↑.Fe ← 0
 *     fin_si
 *     p2↑.Fe ← 0
 *     a ← p2
 *   fin_procedimiento
 *
 * procedimiento actualizarder(E/S arbol: a; E/S logico: sw)
 *   inicio
 *     según_sea a↑.Fe hacer
 *       -1: a↑.Fe ← 0
 *            sw ← falso
 *        0: a↑.Fe ← 1
 *        1: si a↑.der↑.Fe = 1 entonces
 *              rotacionddsimple(a)
 *            si_no
 *              rotaciondidoble(a)
 *            fin_si
 *            sw ← falso
 *
 *     fin_segun
 *   fin_procedimiento
 *
 * procedimiento rotacionddsimple(E/S arbol: a)
 *   var
 *     arbol: p
 *   inicio
 *     p ← a↑.der
 *     a↑.der ← p↑.izq
 *     p↑.izq ← a
 *     p↑.Fe ← 0
 *     a↑.Fe ← 0
 *     a ← p
 *   fin_procedimiento
 *
 * procedimiento rotaciondidoble(E/S arbol: a)
 *   var
 *     arbol: p1, p2
 *   inicio
 *     p1 ← a↑.der
 *     p2 ← p1↑.izq
 *     p1↑.izq ← p2↑.der
 *     p2↑.der ← p1
 *     a↑.der ← p2↑.izq
 *     p2↑.izq ← a
 *     si p2↑.Fe = 1 entonces
 *        a↑.Fe ← -1
 *     si_no
 *        a↑.Fe ← 0
 *     fin_si
 *     si p2↑.Fe = -1 entonces
 *        p1↑.Fe ← 1
 *     si_no
 *        p1↑.Fe ← 0
 *     fin_si
 *     p2↑.Fe ← 0
 *     a ← p2
 *   fin_procedimiento
 */

int main(void)
{
    return 0;
}
