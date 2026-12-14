/*
 * Problema 14.2 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 326-327
 *
 * Enunciado:
 *   Considerar ahora la adición de un nuevo elemento con clave 25 al árbol
 *   anterior e indique los valores para el factor de equilibrio en cada nodo
 *   al terminar el proceso.
 *
 * El libro no da código C para este problema: la solución es una explicación en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Inicialmente el factor de equilibrio para el nuevo nodo será 0 y sw se activa. Al retroceder por el camino de búsqueda el fac-
 * tor de equilibrio del 23 se convertirá en 1 y sw seguirá estando activo. Sin embargo, al llegar al 15 su factor de equilibrio se
 * convierte en 0, esto indica que la subrama izquierda del 29, cuya raíz es el 15, no ha cambiado su altura y por lo tanto la adi-
 * ción del 25 ya no puede afectar el factor de equilibrio de los restantes nodos e implica la desactivación de sw. Los factores
 * de equilibio de los restantes nodos no se modifican.
 */

int main(void)
{
    return 0;
}
