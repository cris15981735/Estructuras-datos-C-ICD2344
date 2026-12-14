/*
 * Problema 14.10 (resuelto) - Capítulo 14, "Problemas básicos"
 * Páginas 335-338
 *
 * Enunciado:
 *   Escribir un pseudocódigo que describa el proceso de borrado de un
 *   elemento en un árbol AVL.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: en eliminar se declara "arbol: a" (ya es el parámetro) y se
 *   usa auxi sin declarar; debería ser "arbol: auxi". Además el libro
 *   repite al final, en dos columnas, rotaciondd2 y rotacionii2. Se
 *   transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * procedimiento borrar(E/S arbol: a; E <tipo_info_nodo>: c; E/S logico: sw)
 *   inicio
 *     si a = nulo entonces
 *        sw ← falso
 *     si_no
 *        si a↑.info = c entonces
 *          eliminar(a, sw)
 *        si_no
 *          si a↑.info > c entonces
 *            borrar(a↑.izq, c, sw)
 *
 *            si sw entonces
 *              actualizarbi(a, sw)
 *            fin_si
 *          si_no
 *            borrar(a↑.der, c, sw)
 *            si sw entonces
 *              actualizarbd(a, sw)
 *            fin_si
 *          fin_si
 *       fin_si
 *     fin_si
 *   fin_procedimiento
 *
 * procedimiento eliminar(E/S arbol: a; E/S logico: sw)
 *   var
 *     arbol: a
 *     <tipo_info_nodo>: e
 *   inicio
 *     si a↑.izq = nulo entonces
 *        auxi ← a
 *        a ← a↑.der
 *        liberar(auxi)
 *        sw ← verdad / * inicialmente se considera que el árbol ha decrecido en altura * /
 *     si_no
 *        si a↑.der = nulo entonces
 *          auxi ← a
 *          a ← a↑.izq
 *          liberar(auxi)
 *          sw ← verdad
 *        si_no
 *          menor(a↑.der, e)
 *          a↑.info ← e
 *          borrar(a↑.der, e, sw)
 *          si sw entonces
 *            actualizarbd(a, sw)
 *          fin_si
 *        fin_si
 *     fin_si
 *   fin_procedimiento
 *
 * procedimiento menor(E arbol: a; E/S <tipo_info_nodo>: e)
 *   inicio
 *     si a↑.izq = nulo entonces
 *        e ← a↑.info
 *     si_no
 *        menor(a↑.izq, e)
 *     fin_si
 *   fin_procedimiento
 *
 * procedimiento actualizarbi(E/S arbol: a; E/S logico: sw)
 *   inicio
 *     según_sea a↑.Fe hacer
 *       -1: a↑.Fe ← 0
 *
 *       0: a↑.Fe ← 1
 *           sw ← falso
 *       1: según_sea a↑.der↑.Fe hacer
 *             1: rotacionddsimple(a)
 *            -1: rotaciondidoble(a)
 *             0: rotaciondd2(a)
 *                sw ← falso
 *           fin_segun
 *     fin_segun
 *   fin_procedimiento
 *
 * procedimiento actualizarbd(E/S arbol: a; E/S logico: sw)
 *   inicio
 *     según_sea a↑.Fe hacer
 *        1: a↑.Fe ← 0
 *        0: a↑.Fe ← -1
 *           sw ← falso
 *      -1: según_sea a↑.izq↑.Fe hacer
 *            -1: rotacioniisimple(a)
 *             1: rotacioniddoble(a)
 *             0: rotacionii2(a)
 *                sw ← falso
 *           fin_segun
 *     fin_segun
 *   fin_procedimiento
 *
 * procedimiento rotaciondd2(E/S arbol: a)
 *   var
 *     arbol: p
 *   inicio
 *     p ← a↑.der
 *     a↑.der ← p↑.izq
 *     p↑.izq ← a
 *     p↑.Fe ← -1
 *     a↑.Fe ← 1
 *     a ← p
 *    fin_procedimiento
 *
 * procedimiento rotacionii2(E/S arbol: a)
 *   var
 *     arbol: p
 *   inicio
 *     p ← a↑.izq
 *     a↑.izq ← p↑.der
 *     p↑.der ← a
 *     p↑.Fe ← 1
 *     a↑.Fe ← -1
 *     a ← p
 *   fin_procedimiento
 *
 * procedimiento rotaciondd2(E/S arbol: a)                   procedimiento rotacionii2(E/S arbol: a)
 *   var                                                       var
 *     arbol: p                                                  arbol: p
 *   inicio                                                    inicio
 *     p ← a↑.der                                                p ← a↑.izq
 *     a↑.der ← p↑.izq                                           a↑.izq ← p↑.der
 *     p↑.izq ← a                                                p↑.der ← a
 *     p↑.Fe ← -1                                                p↑.Fe ← 1
 *     a↑.Fe ← 1                                                 a↑.Fe ← -1
 *     a ← p                                                     a ← p
 *   fin_procedimiento                                         fin_procedimiento
 */

int main(void)
{
    return 0;
}
