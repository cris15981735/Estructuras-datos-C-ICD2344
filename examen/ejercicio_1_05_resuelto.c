/*
 * Ejercicio de examen 1.5 (resuelto) - "Ejercicios de examen" (final del libro)
 * Páginas 436-440
 *
 * Enunciado:
 *   1.5. Crear un programa con las funciones necesarias para la creación e
 *   inserción de elementos en un nuevo tipo de árbol AVL2 (AVL con factor de
 *   equilibrio 2). En una árbol AVL con factor de equilibrio 2 la altura
 *   entre los subárboles izquierdo y derecho de cualquier nodo no podrá
 *   diferir en más de 2 unidades..
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 439).
 *
 * TODO: la figura de ejemplos de factores de equilibrio de la página 438 no
 *   se transcribe. Los árboles de ejemplo con "Deme numero (0 -> Fin)" sí se
 *   transcriben: son salidas del programa (cada nodo con su Fe, el subárbol
 *   derecho arriba).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *    Análisis
 *
 *    La inserción de un elemento en el árbol AVL2 utilizará el algoritmo usual de inserción de un nuevo elemento en un árbol
 *    binario modificado con la finalidad de conseguir que en ningún momento la altura de los subárboles izquierdo y derecho de
 *    un nodo difiera en más de dos unidades. Para poder determinar ésto con facilidad cada uno de los nodos de un AVL tendrá
 *    un campo donde almacenar su factor de equilibrio. El factor de equilibrio de un nodo debe oscilar entre -2, , -1, 0, 1 y 2, y
 *    cualquier otro valor implicaría la reestructuración del árbol.
 *
 * El proceso de inserción consistirá en:
 * • Comparar el elemento a insertar con el nodo raíz; si es mayor avanzar hacia el subárbol derecho, si es menor hacia el
 *   izquierdo y repetir la operación de comparación hasta encontrar un elemento igual o llegar al final del subárbol donde
 *   debiera estar el nuevo elemento.
 * • Cuando se llega al final es porque no se ha encontrado, por lo que se crea un nuevo nodo donde se coloca el elemento y,
 *   tras asignarle un cero como factor de equilibrio, se añade como hijo izquierdo o derecho del nodo anterior según corres-
 *   ponda por la comparación de sus campos de clasificación. En este momento también se activará un interruptor sw para
 *   indicar que el subarbol ha crecido en altura.
 * • Regresar por el camino de búsqueda y si sw está activo calcular el nuevo factor de equilibrio del nodo que está siendo visi-
 *   tado.
 *
 * Los casos a considerar cuando se actualiza el factor de equilibrio (Fe) de un nodo al que se llega tras haber efectuado una
 * inserción en su rama izquierda son:
 *
 * • La rama derecha es más alta que la izquierda en una o dos unidades, por tanto un nuevo elemento en la rama izquierda no
 *   consigue que el subárbol crezca, la altura del subárbol sigue siendo la de su rama derecha que es la mayor y sw se desac-
 *   tiva.
 * • Las ramas izquierda y derecha del nodo considerado tenían anteriormente la misma altura, o bien la rama izquierda era
 *   más alta que la derecha en una unidad, en ambos casos la inserción de un nuevo elemento en la rama izquierda incremen-
 *   ta la altura del subárbol izquierdo.
 * • La rama izquierda era más alta que la derecha en dos unidades y un nuevo elemento en la rama izquierda rompe el equi-
 *   librio del árbol y hace que sea necesaria su reestructuración. El subárbol reestructurado no ha crecido y por tanto no puede
 *   modificar la diferencia de alturas entre las ramas derecha e izquierda de los nodos superiores, sw se desactiva.
 *
 * La actualización del factor de equilibrio de un nodo al que se llega tras haber efectuado una inserción en su rama derecha
 * son similares:
 *
 * • La rama izquierda era más alta que la derecha, así que un nuevo elemento en la rama derecha no consigue que el subárbol
 *   crezca y sw se desactiva.
 * • Las ramas izquierda y derecha del nodo considerado tenían anteriormente la misma altura o bien la rama derecha era más
 *   alta que la izquierda en una unidad, por lo que, al insertar un elemento en la rama derecha, la altura del subárbol se incre-
 *   menta.
 * • La rama derecha era más alta que la izquierda en dos unidades y un nuevo elemento en la rama derecha rompe el equili-
 *   brio del árbol y hace que sea necesaria su reestructuración. La reestructuración consigue que la rama donde se ha inserta-
 *   do el elemento no crezca, entonces sw se desactiva.
 * • Durante el proceso de inserción, al actualizar los factores de equilibrio, si un nodo deja de cumpir el criterio de equilibrio
 *   (factor de equilibrio entre -2 y 2) el árbol deberá ser reestructurado. Reestructurar un árbol significa rotar los nodos del
 *   mismo.
 * • Cuando la inserción se ha efectuado en la rama derecha las distintas situaciones que pueden presentarse para el nodo des-
 *   equilibrado son:
 *
 *   Fe del nodo que requiere reestructuración (valor no permitido)                                         3     3      3      3
 *
 *   Fe del nodo anterior                                                                                   2     1    -1     -2
 *
 *   [Figura: cuatro ejemplos de árboles con los factores de equilibrio (Fe) de los nodos.
 *   TODO: figura no transcrita (página 438).]
 *
 *   Se originarán pues rotaciones derecha-derecha y derecha izquierda. En las rotaciones derecha izquierda para el cálculo del
 *   factor de equilibrio es necesario tener en cuenta también la situación del antepenúltimo nodo visitado.
 *
 *    Fe del nodo que requiere reestructuración                               3        3    3        3       3       3       3   3
 *
 *    Fe del nodo anterior                                                    -1      -1   -1       -1      -2      -2   -2      -2
 *
 *    Fe del nodo anterior al anterior                                        1        2   -1       -2       1       2   -1      -2
 *
 *   Las inserciones en la rama izquierda del nodo que se está considerando plantean situaciones simétricas.
 *
 *    Fe del nodo que requiere reestructuración (valor no permitido)                                        -3      -3   -3      -3
 *
 *    Fe del nodo anterior                                                                                  2        1   -1      -2
 *
 *   Por ejemplo, dado el siguiente árbol.
 *
 *       90 (Fe=0)
 *    80 (Fe=-2)
 *                 60 (Fe=0)
 *            50 (Fe=1)
 *        40 (Fe=0)
 *            30 (FE=-1)
 *                 20 (Fe=0)
 *
 *    Deme numero (0 -> Fin): 70
 *
 * al insertar el 70 se requiere una rotación izquierda-derecha,
 *
 *  Fe del nodo que requiere reestructuración                      -3
 *
 *  Fe del nodo anterior                                            1
 *
 *  Fe del nodo anterior al anterior                                2
 *
 * y el resultado que se obtiene es:
 *
 *          90 (Fe=0)
 *      80 (Fe=-1)
 *               70 (Fe=0)
 *          60 (Fe=1)
 *  50 (Fe=0)
 *      40 (FE=-2)
 *           30 (Fe=-1)
 *                20 (Fe=0)
 *
 * Si el árbol hubiera sido este otro
 *
 *          90 (Fe=0)
 *  80 (Fe=-2)
 *              50 (Fe=-1)
 *                    45 (Fe=0)
 *          40 (Fe=0)
 *              30 (Fe=-1)
 *                    20 (Fe=0)
 *
 *  Deme numero (0 -> Fin): 42
 *
 * y se inserta el 42 la situación que se produce es:
 *
 *  Fe del nodo que requiere reestructuración                      -3
 *
 *  Fe del nodo anterior                                            1
 *
 *  Fe del nodo anterior al anterior                               -2
 *
 * lo que también se arregla con rotación izquierda-derecha.
 *
 *          90 (Fe=0)
 *      80 (Fe=-1)
 *  50 (Fe=-1)
 *          45 (Fe=-1)
 *                42 (Fe=0)
 *      40 (FE=0)
 *           30 (Fe=-1)
 *               20 (Fe=0)
 *
 * Codificación (Se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
