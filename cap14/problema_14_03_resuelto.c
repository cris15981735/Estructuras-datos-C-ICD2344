/*
 * Problema 14.3 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 327-329
 *
 * Enunciado (enunciado reescrito):
 *   Describir el proceso de eliminación del nodo con clave 91 del siguiente
 *   árbol.
 *   [Figura de la página 327 transcrita a texto; una línea de puntos va del
 *   80 al 50:]
 *     80 (FE -2)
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
 *     └─D 90 (FE 0)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 95 (FE 0)
 *           ├─I 93 (FE 0)
 *           └─D 98 (FE 0)
 *   Notación de las figuras: I = hijo izquierdo, D = hijo derecho y
 *   FE = factor de equilibrio que muestra el libro junto a cada nodo
 *   (cuando no muestra ninguno, solo va la clave).
 *
 * El libro no da código C para este problema: la solución es una traza (seguimiento) con figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Las figuras del libro (páginas 327-329) se transcriben como árboles en
 *   texto, con la misma notación del enunciado.
 *
 * OBSERVACIÓN: la figura que el libro pone bajo el enunciado no contiene el
 *   91: es el árbol con el 80 desequilibrado (FE -2) que vuelve a aparecer en
 *   la página 329. El árbol que corresponde al texto (con el 91 como hijo
 *   izquierdo del 93) es el resultado del problema 14.1 (página 326). Además,
 *   la primera figura de la solución (página 327) ya es el árbol final, y en
 *   la segunda figura de la página 328 el 90 aparece con FE 1 aunque el texto
 *   dice que pasa a 0. Se transcribe todo tal cual.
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
 * [Figura (página 327)]
 *     45 (FE 0)
 *     ├─I 29 (FE -1)
 *     │  ├─I 15 (FE -1)
 *     │  │  ├─I 7 (FE 0)
 *     │  │  │  ├─I 5 (FE 0)
 *     │  │  │  └─D 8 (FE 0)
 *     │  │  └─D 23 (FE 0)
 *     │  └─D 34 (FE 1)
 *     │     └─D 40 (FE 0)
 *     └─D 80 (FE 0)
 *        ├─I 50 (FE 1)
 *        │  ├─I 47
 *        │  └─D 60 (FE 1)
 *        │     └─D 64 (FE 0)
 *        └─D 90 (FE 0)
 *           ├─I 82 (FE 1)
 *           │  └─D 88 (FE 0)
 *           └─D 95 (FE 0)
 *              ├─I 93 (FE 0)
 *              └─D 98 (FE 0)
 *
 * La rotación derecha-derecha pone los factores de equilibrio del 93 y 95 a cero. La variable sw no conmuta, pues como se
 * puede observar el subárbol sigue decreciendo.
 *
 * [Figura (página 328): solo la parte derecha del árbol]
 *     80 (FE -1)
 *     ├─I (subárbol izquierdo, dibujado solo en parte: 50, 60 (FE 1), 64 (FE 0))
 *     └─D 90 (FE 1)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 95 (FE 0)
 *           ├─I 93 (FE 0)
 *           └─D 98 (FE 0)
 *
 * El proceso de actualización de los factores de equilibrio continua. Como el borrado se ha efectuado en la rama derecha del
 * 90 a su factor de equilibrio se le resta una unidad. La variable sw sigue sin conmutar y se pasa a actualizar el factor de equi-
 * librio del 80. Para el 80 el borrado se ha efectuado por su rama derecha y por tanto a su factor de equilibrio también hay que
 * restarle una unidad.
 *
 * [Figuras (página 328), antes y después de actualizar el 80]
 *     80 (FE -1)
 *     ├─I (subárbol izquierdo, dibujado solo en parte: 50, 60 (FE 1), 64 (FE 0))
 *     └─D 90 (FE 0)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 95 (FE 0)
 *           ├─I 93 (FE 0)
 *           └─D 98 (FE 0)
 *
 *     80 (FE -2)
 *     ├─I (subárbol izquierdo, dibujado solo en parte: 50, 60 (FE 1), 64 (FE 0))
 *     └─D 90 (FE 1)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 95 (FE 0)
 *           ├─I 93 (FE 0)
 *           └─D 98 (FE 0)
 *
 * Se produce nuevamente un factor de equilibrio no permitido que obliga a la reestructuración. La clase de rotación la deter-
 * minan los factores de equilibrio del 80 (nodo desequilibrado) y su hijo por la rama contraria a aquella en la que se está efec-
 * tuando el borrado, es decir el 45 y resulta ser una rotación izquierda-izquierda. La línea de puntos en la figura marca donde
 * tiene que situarse el nodo 80.
 *
 * [Figura (página 329); la línea de puntos va del 80 al 50]
 *     80 (FE -2)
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
 *     └─D 90 (FE 0)
 *        ├─I 82 (FE 1)
 *        │  └─D 88 (FE 0)
 *        └─D 95 (FE 0)
 *           ├─I 93 (FE 0)
 *           └─D 98 (FE 0)
 *
 * Esta segunda rotación es ya la última, puesto que se ha llegado a nivel de la raíz y el árbol resultante del borrado del 91 es
 * pues el siguiente:
 *
 * [Figura (página 329): árbol final]
 *     45 (FE 0)
 *     ├─I 29 (FE -1)
 *     │  ├─I 15 (FE -1)
 *     │  │  ├─I 7 (FE 0)
 *     │  │  │  ├─I 5 (FE 0)
 *     │  │  │  └─D 8 (FE 0)
 *     │  │  └─D 23 (FE 0)
 *     │  └─D 34 (FE 1)
 *     │     └─D 40 (FE 0)
 *     └─D 80 (FE 0)
 *        ├─I 50 (FE 1)
 *        │  ├─I 47
 *        │  └─D 60 (FE 1)
 *        │     └─D 64 (FE 0)
 *        └─D 90 (FE 0)
 *           ├─I 82 (FE 1)
 *           │  └─D 88 (FE 0)
 *           └─D 95 (FE 0)
 *              ├─I 93 (FE 0)
 *              └─D 98 (FE 0)
 */

int main(void)
{
    return 0;
}
