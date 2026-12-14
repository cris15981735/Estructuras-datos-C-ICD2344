/*
 * Problema 14.3 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 327-329
 *
 * Enunciado:
 *   Describir el proceso de eliminación del nodo con clave 91 del siguiente
 *   árbol.
 *   [Figura: árbol AVL con factores de equilibrio (página 327); no se
 *   transcribe, ver TODO]
 *
 * El libro no da código C para este problema: la solución es una traza (seguimiento) con figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: las figuras (el árbol inicial con sus factores de equilibrio y los
 *   árboles tras cada paso y rotación) no se transcriben; ver páginas
 *   327-329. Se transcribe el texto de la solución.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * En primer lugar se busca el elemento. Una vez localizado, como es una hoja, se borra, se activa sw y se retrocede por el cami-
 * no de búsqueda actualizando los factores de equilibrio. Como el borrado se ha efectuado por la izquierda al factor de equi-
 * librio del 93 habría que sumarle una unidad y pasaría a ser 2, situación no permitida que requiere una rotación. La clase de
 * rotación la definen los factores de equilibrio del 93 y 95 (su hijo por la rama contraria a aquella en la que se está efectuan-
 * do el borrado) y resulta ser una rotación simple derecha-derecha.
 *
 * [Figura (página 328)]
 *
 * La rotación derecha-derecha pone los factores de equilibrio del 93 y 95 a cero. La variable sw no conmuta, pues como se
 * puede observar el subárbol sigue decreciendo.
 *
 * [Figura (página 328)]
 *
 * El proceso de actualización de los factores de equilibrio continua. Como el borrado se ha efectuado en la rama derecha del
 * 90 a su factor de equilibrio se le resta una unidad. La variable sw sigue sin conmutar y se pasa a actualizar el factor de equi-
 * librio del 80. Para el 80 el borrado se ha efectuado por su rama derecha y por tanto a su factor de equilibrio también hay que
 * restarle una unidad.
 *
 * [Figura (página 328)]
 *
 * Se produce nuevamente un factor de equilibrio no permitido que obliga a la reestructuración. La clase de rotación la deter-
 * minan los factores de equilibrio del 80 (nodo desequilibrado) y su hijo por la rama contraria a aquella en la que se está efec-
 * tuando el borrado, es decir el 45 y resulta ser una rotación izquierda-izquierda. La línea de puntos en la figura marca donde
 * tiene que situarse el nodo 80.
 *
 * [Figura (página 329)]
 *
 * Esta segunda rotación es ya la última, puesto que se ha llegado a nivel de la raíz y el árbol resultante del borrado del 91 es
 * pues el siguiente:
 *
 * [Figura: árbol final (página 329)]
 */

int main(void)
{
    return 0;
}
