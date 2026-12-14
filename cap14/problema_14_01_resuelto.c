/*
 * Problema 14.1 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 325-326
 *
 * Enunciado:
 *   Describir paso a paso el proceso de inserción de un nodo con clave 7 en
 *   el árbol que se muesta a continuación.
 *   [Figura: árbol AVL con el factor de equilibrio de cada nodo (página 325);
 *   no se transcribe, ver TODO]
 *
 * El libro no da código C para este problema: la solución es una traza (seguimiento) con figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: las figuras (el árbol AVL con los factores de equilibrio antes de
 *   insertar, tras insertar el 7 y tras la rotación) no se transcriben; ver
 *   páginas 325-326. Se transcribe el texto de la solución.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * En primer lugar se baja buscando si el elemento existe o, en caso de que no exista, la posición de inserción. Cuando se des-
 * cubre que la clave 7 no existe se crea un nuevo nodo y se inserta. Tras insertar el 7, se sube por el camino seguido para loca-
 * lizar la posición de inserción actualizando los factores de equilibrio de los diferentes nodos según van siendo visitados.
 *
 * [Figura: árbol tras insertar el 7 (página 326)]
 *
 * Al llegar al nodo con valor 8 se observa que toma como factor de equilibrio -2 y, puesto que no está permitido que un nodo
 * tenga como factor de equilibrio -2, se hace necesaria una reestructuración. La clase de rotación la determinan los factores de
 * equilibrio del 8 y del 5 (elemento anterior en rama donde se ha efectuado la inserción) y será una rotación izquierda-dere-
 * cha.
 *
 * [Figura: árbol tras la rotación izquierda-derecha (página 326)]
 *
 * Tras la reestructuración ya no hace falta actualizar los factores de equilibrio de los nodos que ocupan posiciones preceden-
 * tes en el camino de búsqueda. Es decir, a partir de ese momento, se ha conseguido que la subrama no crezca en altura y por
 * tanto ya no puede originar la modificación del factor de equilibrio de ningún nodo que se encuentre en posición superior ni
 * se van a producir más rotaciones.
 */

int main(void)
{
    return 0;
}
