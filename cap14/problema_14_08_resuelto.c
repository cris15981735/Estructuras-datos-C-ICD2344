/*
 * Problema 14.8 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 332-333
 *
 * Enunciado:
 *   Eliminar las claves de los árboles construidos en el ejercicio 14.7 en
 *   el orden primero en entrar primero en salir.
 *
 * El libro no da código C para este problema: la solución es una serie de figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Notación de los árboles transcritos de las figuras:
 *   raíz(izquierdo,derecho); "-" es un subárbol vacío y una hoja se escribe
 *   solo con su clave.
 *
 * Árboles transcritos de la figura de la página 332, uno por cada borrado
 *   (orden de inserción del 14.7).
 *
 * TODO: los apartados c) y d) están en la página web del libro (página 332).
 *
 * OBSERVACIÓN: en b) el primer árbol pone 60(40,50), que no es de búsqueda;
 *   el árbol AVL de 5..60 es 30(10(5,20),50(40,60)). Además entre
 *   30(20,50(40,60)) y 50(40,60) falta el paso del borrado del 20. Se
 *   transcribe la figura tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (apartado c y d se encuentra en la página Web del libro)
 *
 * a) 40(20(10,-),80(70,100))
 *    40(20,80(70,100))
 *    40(20,80(70,-))
 *    70(40,80)
 *    70(40,-)
 *    70
 *
 * b) 30(10(5,20),60(40,50))
 *    30(10(-,20),50(40,60))
 *    30(20,50(40,60))
 *    50(40,60)
 *    50(-,60)
 *    60
 */

int main(void)
{
    return 0;
}
