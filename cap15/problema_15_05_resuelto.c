/*
 * Problema 15.5 (resuelto) - Capítulo 15, "Problemas básicos"
 * Páginas 356-358
 *
 * Enunciado:
 *   Escribir el pseudocódigo del proceso de inserción de de un registro en
 *   un árbol B.
 *
 * El libro no da código C para este problema: la solución es pseudocódigo.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Solución
 *
 *  algoritmo insertar(E/S ArbolB: Raíz; E <tipo_clave>: ClaveAInsertar)
 *   var
 *    lógico: SubirClave
 *    <tipo_clave>: ClaveASubir
 *    ArbolB: NuevaRamaDer, Nueva
 *   inicio
 *    BuscarClavePropagarDivisión(Raíz, ClaveAInsertar, SubirClave, ClaveASubir, NuevaRamaDer)
 *
 *   si SubirClave entonces
 *     / *
 *     Indica que el árbol estaba vacío o que la raíz ha necesitado dividirse y es necesario crear
 *     una nueva raíz y subir a ella la clave intermedia de la anterior
 *     * /
 *     reservar(Nueva)
 *     Nueva^.Cont ← 1
 *     Nueva^.Clave[1] ← ClaveASubir
 *     Nueva^.Rama[1] ← NuevaRamaDer
 *     Nueva^.Rama[0] ← Raíz
 *     Raíz ← Nueva
 *   Fin_si
 *  Fin_algoritmo
 *
 * algoritmo BuscarClavePropagarDivisión(E ArbolB: A; E <tipo_clave>: Cl;
 *                                         S lógico: SubirClave;                                 S
 *                                         <tipo_clave>: ClaveASubir;                            S
 *                                         ArbolB: NuevaRamaDer)
 * var
 *   entero: P                          / *número de rama por la que se continúa la búsqueda* /
 *   lógico: Encontrada                                         / *si ya existe no se inserta* /
 * inicio
 *   si A = nulo entonces
 *     / *termina el proceso recursivo y retorna para realizar la inserción* /
 *     SubirClave ← verdad
 *     ClaveASubir ← Cl
 *     NuevaRamaDer ← nulo
 *   si_no
 *      <Se recorre la página apuntada por raíz comparando sus claves con la que se desea insertar
 *      (Cl), de esta forma, o se localiza la clave o se obtiene la posición (P) la de rama por donde
 *      debiera continuar el proceso de búsqueda>
 *     si Encontrada entonces
 *         / *la clave ya existe y no se puede insertar* /
 *         SubirClave ← falso
 *     si_no
 *       BuscarClavePropagarDivisión(A^.Rama[p], Cl, SubirClave, ClaveASubir, NuevaRamaDer)
 *        / *Las llamadas recursivas devuelven el control a este punto, por tanto
 *         siempre se ejecuta la sentencia siguiente* /
 *         si SubirClave entonces
 *          si A^.Cont < m entonces
 *             InsertarEnPágina(A, ClaveASubir, NuevaRamaDer, P)
 *             SubirClave ← falso
 *          si_no
 *              / *Como no hay espacio llama a DividirPágina que recibe a través de ClaveASubir y
 *              NuevaRamaDer la clave y rama a insertar. DividirPágina crea una nueva página y copia
 *              en ella las claves y ramas adecuadas. Además, el procedimiento selecciona entre ambas
 *              páginas la apropiada e inserta la clave y rama recibidas en la posición que les corres-
 *              ponde dentro de la página. Por último, envía la clave más a la derecha de la página
 *              izquierda y el puntero a la página creada, mediante ClaveASubir y NuevaRamaDer, hacia
 *              arriba para una inserción posterior en otra página* /
 *              DividirPágina(A, ClaveASubir, NuevaRamaDer, P, ClaveASubir, NuevaRamaDer)
 *          fin_si
 *        fin_si
 *
 *      fin_si
 *    fin_si
 *  fin_procedimiento
 */

int main(void)
{
    return 0;
}
