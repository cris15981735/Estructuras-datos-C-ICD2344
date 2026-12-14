/*
 * Problema 15.4 (resuelto) - Capítulo 15, "Problemas de seguimiento"
 * Página 356
 *
 * Enunciado:
 *   En el árbol R del problema anterior, eliminar la clave 91 y dibujar el
 *   árbol resultante. Eliminar, ahora la clave 48. Dibujar el árbol
 *   resultante, ¿ha habido reducción en el número de nodos?
 *
 * El libro no da código C para este problema: la solución es el dibujo de los árboles resultantes.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Las figuras se transcriben. Notación de árboles B: [k1 k2 ...] es una
 *   página con sus claves; [claves]{hijo1 hijo2 ...} indica sus ramas de
 *   izquierda a derecha.
 *
 * OBSERVACIÓN: en la segunda figura el libro muestra la página [91 121],
 *   pero tras el primer borrado esa página era [90 121] y el 91 ya se había
 *   eliminado. Lo correcto es [89 126]{[22 35 57 80] [90 121] [132 170 190]}
 *   (se conserva la figura del libro).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Resultado
 *
 * Tras eliminar la clave 91:
 * [Figura transcrita:]
 * R: [48 89 126]{[22 35] [57 80] [90 121] [132 170 190]}
 *
 * Tras eliminar la clave 48:
 * [Figura transcrita:]
 * R: [89 126]{[22 35 57 80] [91 121] [132 170 190]}
 *
 * Como se puede observar hay reducción en el número de nodos.
 */

int main(void)
{
    return 0;
}
