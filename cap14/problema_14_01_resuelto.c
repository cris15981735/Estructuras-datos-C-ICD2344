/*
 * Problema 14.1 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 325-326
 *
 * Enunciado (enunciado reescrito):
 *   Describir paso a paso el proceso de inserción de un nodo con clave 7 en
 *   el árbol que se muesta a continuación.
 *   [Figura de la página 325 transcrita a texto:]
 *     80 (FE -1)
 *     ├─I 45 (FE -1)
 *     │  ├─I 29 (FE -1)
 *     │  │  ├─I 15 (FE -1)
 *     │  │  │  ├─I 8 (FE -1)
 *     │  │  │  │  └─I 5 (FE 0)
 *     │  │  │  └─D 23 (FE 0)
 *     │  │  └─D 34 (FE 1)
 *     │  │     └─D 40 (FE 0)
 *     │  └─D 50 (FE 1)
 *     │     ├─I 47 (FE 0)
 *     │     └─D 60 (FE 1)
 *     │        └─D 64 (FE 0)
 *     └─D 90 (FE 1)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 93 (FE 1)
 *           ├─I 91 (FE 0)
 *           └─D 95 (FE 1)
 *              └─D 98 (FE 0)
 *   Notación de las figuras: I = hijo izquierdo, D = hijo derecho y
 *   FE = factor de equilibrio que muestra el libro junto a cada nodo.
 *
 * El libro no da código C para este problema: la solución es una traza (seguimiento) con figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Las figuras del libro (páginas 325-326) se transcriben como árboles en
 *   texto, con la misma notación del enunciado.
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
 * [Figura (página 325): árbol tras insertar el 7; el libro marca con una
 *  flecha el camino de búsqueda de regreso hacia la raíz]
 *     80 (FE -1)
 *     ├─I 45 (FE -1)
 *     │  ├─I 29 (FE -1)
 *     │  │  ├─I 15 (FE -1)
 *     │  │  │  ├─I 8 (FE -2)
 *     │  │  │  │  └─I 5 (FE 1)
 *     │  │  │  │     └─D 7 (FE 0)
 *     │  │  │  └─D 23 (FE 0)
 *     │  │  └─D 34 (FE 1)
 *     │  │     └─D 40 (FE 0)
 *     │  └─D 50 (FE 1)
 *     │     ├─I 47 (FE 0)
 *     │     └─D 60 (FE 1)
 *     │        └─D 64 (FE 0)
 *     └─D 90 (FE 1)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 93 (FE 1)
 *           ├─I 91 (FE 0)
 *           └─D 95 (FE 1)
 *              └─D 98 (FE 0)
 *
 * Al llegar al nodo con valor 8 se observa que toma como factor de equilibrio -2 y, puesto que no está permitido que un nodo
 * tenga como factor de equilibrio -2, se hace necesaria una reestructuración. La clase de rotación la determinan los factores de
 * equilibrio del 8 y del 5 (elemento anterior en rama donde se ha efectuado la inserción) y será una rotación izquierda-dere-
 * cha.
 *
 * [Figura (página 326): árbol tras la rotación izquierda-derecha]
 *     80 (FE -1)
 *     ├─I 45 (FE -1)
 *     │  ├─I 29 (FE -1)
 *     │  │  ├─I 15 (FE -1)
 *     │  │  │  ├─I 7 (FE 0)
 *     │  │  │  │  ├─I 5 (FE 0)
 *     │  │  │  │  └─D 8 (FE 0)
 *     │  │  │  └─D 23 (FE 0)
 *     │  │  └─D 34 (FE 1)
 *     │  │     └─D 40 (FE 0)
 *     │  └─D 50 (FE 1)
 *     │     ├─I 47 (FE 0)
 *     │     └─D 60 (FE 1)
 *     │        └─D 64 (FE 0)
 *     └─D 90 (FE 1)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 93 (FE 1)
 *           ├─I 91 (FE 0)
 *           └─D 95 (FE 1)
 *              └─D 98 (FE 0)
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
