/*
 * Problema 15.6 (resuelto) - Capítulo 15, "Problemas básicos"
 * Páginas 358-359
 *
 * Enunciado:
 *   Escribir el pseudocódigo del proceso de borrado de físico de un registro
 *   con una determinada clave en un árbol B.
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
 *  algoritmo borrar(E/S ArbolB: Raíz; E <tipo_clave>: ClaveABorrar)
 *    var
 *     lógico: Encontrada
 *     ArbolB: Auxi
 *    inicio
 *     BuscarClavePropagarFusion(Raíz, ClaveABorrar, Encontrada);
 *     si no Encontrada entonces
 *       / *La clave no está* /
 *     si_no
 *       si (Raiz^.Cont=0) entonces
 *         / *La raíz se ha quedado vacía* /
 *         <Se sustituye por Raiz^.Rama[0] y se libera el nodo apuntado anteriormente
 *         por ella>
 *       fin_si
 *      fin_si
 *  fin_algoritmo
 *
 *  algoritmo BuscarClavePropagarFusion(E ArbolB: A; E <tipo_clave>: Cl; S lógico: Encontrada)
 *  var
 *      entero: P
 *      <tipo_clave>: sucesora
 *  inicio
 *      si Arbolvacio(A) entonces
 *         Encontrada ← falso
 *      si_no
 *       <Se recorre la página apuntada por Raíz comparando sus claves con la buscada, de esta forma,
 *       o se localiza la clave o se obtiene el número de la rama, P, por donde debiera continuar el
 *       proceso de búsqueda>
 *       si <se encuentra la clave> entonces
 *         si <está en una hoja> entonces
 *             <se quita>
 *         si_no
 *              <se busca la clave menor en la rama derecha de la actual, es decir la que sigue en valor
 *              a la actual. Se copia en la clave a borrar dicha clave menor y se manda eliminar la
 *              duplicada en su nodo, el procedimiento se llama a sí mismo para eliminar la clave en la
 *              hoja>
 *         fin_si
 *       si_no
 *         <el procedimiento se llama a sí mismo para intentar eliminar la clave en la rama obtenida>
 *       fin_si
 *       / *Las llamadas recursivas devuelven el control a este punto del procedimiento* /
 *       si <el nodo hijo no es una hoja y tiene un número de claves menor que el mínimo
 *       necesario> entonces
 *       / *la página de la rama está desocupada y habrá que arreglarla modificando la clave en el padre
 *
 *     y añadiendo elementos a la desocupada de la página de la izquierda, de la de la derecha o bien
 *     fusionar dos páginas. El proceso de fusión puede propagarse hacia arriba y llegar a disminuir
 *     la altura del árbol en una unidad* /
 *     Arreglar(A, P)
 *    fin_si
 *  fin_si
 * fin_algoritmo
 */

int main(void)
{
    return 0;
}
