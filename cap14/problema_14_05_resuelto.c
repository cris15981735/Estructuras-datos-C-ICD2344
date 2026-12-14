/*
 * Problema 14.5 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 330-331
 *
 * Enunciado:
 *   Dada la secuencia de claves enteras: 100, 29, 71, 82, 48, 39, 101, 22,
 *   46, 17, 3, 20, 25, 10. Representar gráficamente el árbol AVL
 *   correspondiente. Eliminar claves consecutivamente hasta encontrar un
 *   desequilibrio y dibujar la estructura del árbol tras efectuarse la
 *   oportuna restauración.
 *
 * El libro no da código C para este problema: la solución es una figura con los árboles.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Notación de los árboles transcritos de las figuras:
 *   raíz(izquierdo,derecho); "-" es un subárbol vacío y una hoja se escribe
 *   solo con su clave.
 *
 * Árboles transcritos de las figuras de la página 330.
 *
 * OBSERVACIÓN: la segunda figura no cuadra con el texto: sigue apareciendo
 *   el 29 (que se acaba de eliminar), falta el 22 y el 46 sale dos veces.
 *   Aplicando el borrado (el 29 se sustituye por su único hijo 25 y se rota
 *   en el 22) el subárbol izquierdo quedaría 17(3(-,10),22(20,25))
 *   (comprobado con el código del 14.12). Se transcribe la figura tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * El árbol AVL que resulta es:
 *
 * 39(22(17(3(-,10),20),29(25,-)),71(48(46,-),100(82,101)))
 *
 * Se elimina el 100 y a continuación el 29. Al suprimir el 29 es necesario efectuar una restauración del tipo rotación simple y
 * el árbol queda con la siguiente estructura.
 *
 * 39(17(3(-,10),29(20,46)),71(48(46,-),101(82,-)))
 */

int main(void)
{
    return 0;
}
