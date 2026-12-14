/*
 * Problema 7.4 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Páginas 156-157
 *
 * Enunciado:
 *   Construir el TAD Natural con los constructores Cero y Sucesor y las
 *   operaciones Escero, Igual, Suma, Antecesor, Diferencia, Producto, Menor.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: errores del libro que se transcriben tal cual: (1) la
 *   sintaxis da Producto(Natural, Natural) -> Boolean, debería ser ->
 *   Natural; (2) las ecuaciones de Menor están invertidas: Menor(n, Cero)
 *   debería ser falso y Menor(Cero, Sucesor(n)) verdad.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis del problema
 *
 * Si los constructores son Cero y Sucesor hay que expresar todas las operaciones en función de ellas. Se usa Error para indi-
 * car las excepciones. Además como no hay ambigüedad en la expresión de los elementos no es necesario indicar ecuaciones
 * entre los constructores. El significado de las operaciones es:
 *
 * Cero: Da el número natural 0.
 * Sucesor: El sucesor de un número natural es el natural que le sigue en su orden. El sucesor de 2 es el 3.
 * Antecesor: El antecesor de un número natural es el natural que le precede en el orden. El antecesor del 5 es 4.
 * Suma: Realiza la suma de dos Naturales (2+3 =5).
 * Diferencia: Da la diferencia de dos Naturales (3-2 =1).
 * Producto: Da el producto de dos Naturales (2*3 = 6).
 * Escero: Indica si un Natural es el número cero.
 * Igual: Indica si dos Natuales son iguales.
 *
 * Solución
 *
 * TAD Natural(VALORES: números enteros positivos con el cero;
 *          OPERACIONES: Cero, Sucesor, Escero, Igual, Suma, Antecesor, Diferencia, Producto, Menor)
 *
 * Sintaxis:
 *   *Cero                                      → Natural
 *   *Sucesor(Natural)                          → Natural
 *   Escero(Natural)                            → Boolean
 *   Igual(Natural, Natural)                    → Boolean
 *   Suma(Natural, Natural)                     → Natural
 *   Antecesor(Natural)                         → Natural
 *   Diferencia(Natural, Natural)               → Natural
 *   Producto(Natural, Natural)                 → Boolean
 *   Menor(Natural, Natural)                    → Boolean
 *
 * Semántica: para todo m, n de tipo natural
 *   EsCero(Cero)                       ⇒ verdad
 *   EsCero(Sucesor(n))                 ⇒ falso
 *   Igual(Cero, n)                     ⇒ EsCero(n)
 *   Igual(Sucesor(n), Cero)            ⇒ falso
 *   Igual(Sucesor(n), Sucesor(m))      ⇒ Igual(n, m)
 *   Suma(Cero, n)                      ⇒ n
 *   Suma(Sucesor(m), n)                ⇒ Sucesor(Suma(m, n))
 *   Antecesor(Cero)                    ⇒ Error
 *   Antecesor(Sucesor(n))              ⇒ n
 *   Diferencia(n, Cero)                ⇒ n
 *   Diferencia(Cero, Sucesor(n))       ⇒ Error
 *   Diferencia(Sucesor(m), Sucesor(n)) ⇒ Diferencia(m, n)
 *   Producto(Cero,n)                   ⇒ Cero
 *   Producto(Sucesor(n), m)            ⇒ Suma(Producto(n, m),m)
 *
 *   Menor(n, Cero)                             ⇒ verdad
 *   Menor(Cero, Sucesor(n))                    ⇒ falso
 *   Menor(Sucesor(m), Sucesor(n))              ⇒ Menor(m, n)
 */

int main(void)
{
    return 0;
}
