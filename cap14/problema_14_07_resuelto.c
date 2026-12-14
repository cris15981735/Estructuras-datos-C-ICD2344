/*
 * Problema 14.7 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Páginas 331-332
 *
 * Enunciado:
 *   Insertar las claves en el orden indicado a fin de incorporarlas a un
 *   árbol AVL. a) 10 , 100 , 20 , 80, 40 70 b) 5 , 10, 20, 30, 40, 50, 60 c)
 *   50, 100, 40, 5, 110, 20, 60, 65 d) 10, 100, 20, 90, 30, 80, 40, 70, 50,
 *   60
 *
 * El libro no da código C para este problema: la solución es una serie de figuras.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Notación de los árboles transcritos de las figuras:
 *   raíz(izquierdo,derecho); "-" es un subárbol vacío y una hoja se escribe
 *   solo con su clave.
 *
 * Árboles transcritos de las figuras de las páginas 331-332, uno por cada
 *   inserción.
 *
 * TODO: los apartados c) y d) están en la página web del libro (página 331).
 *
 * OBSERVACIÓN: en el apartado b) el libro solo muestra los árboles hasta la
 *   inserción del 40; faltan el 50 y el 60.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (apartado c y d se encuentra en la página Web del libro)
 *
 * a) 10
 *    10(-,100)
 *    20(10,100)
 *    20(10,100(80,-))
 *    20(10,80(40,100))
 *    40(20(10,-),80(70,100))
 *
 * b) 5
 *    5(-,10)
 *    10(5,20)
 *    10(5,20(-,30))
 *    10(5,30(20,40))
 */

int main(void)
{
    return 0;
}
