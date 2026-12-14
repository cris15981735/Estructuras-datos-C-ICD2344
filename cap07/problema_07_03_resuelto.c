/*
 * Problema 7.3 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Páginas 155-156
 *
 * Enunciado:
 *   Construir el TAD Entero con los constructores Cero, Sucesor y Antecesor
 *   y las operaciones: Suma, Diferencia y Producto.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el análisis habla de "Predecesor" y la lista de operaciones
 *   de "Resta"; en la sintaxis son Antecesor y Diferencia. Se transcribe tal
 *   cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Si los constructores son Cero, Sucesor, y Antecesor puesto que hay ambigüedad en la expresión de los elementos es nece-
 * sario expresar ecuaciones entre los constructores.
 *         -1 = Predecesor(Cero) = Predecesor(Predecesor(Sucesor(Cero)))
 * El significado de las operaciones es:
 *
 * Cero. Da el número entero 0.
 * Sucesor. El sucesor de un número entero es el entero que le sigue en su orden natural. El sucesor de -3 es -2.
 * Antecesor. El antecesor de un número entero es el entero que le precede en el orden natural. El antecesor del 5 es 4.
 * Suma. Realiza la suma de dos enteros (2+3 = 5).
 * Diferencia. Da la diferencia de dos enteros (2-3 = -1).
 * Producto. Da el producto de dos enteros (2*(-3)) = -6).
 *
 * Solución
 *
 * TAD Entero(VALORES: Números enteros;
 *            OPERACIONES: Cero, Sucesor, Antecesor, Suma, Resta Producto)
 *
 * Sintaxis:
 *   *Cero                                      → Entero
 *   *Sucesor(Entero)                           → Entero
 *   *Antecesor(Entero)                         → Entero
 *   Suma(Entero, Entero)                       → Entero
 *   Diferencia(Entero, Entero)                 → Entero
 *   Producto(Entero, Entero)                   → Entero
 *
 * Semántica: para todo m, n de tipo entero
 *   Sucesor(Antecesor(n))           ⇒ n
 *   Antecesor(Sucesor(n))           ⇒ n
 *   Suma(n, Cero)                   ⇒ n
 *   Suma(n, Sucesor(m))             ⇒ Sucesor(Suma(n, m))
 *   Suma(n, Antecesor(m))           ⇒ Antecesor(Suma(n, m))
 *   Diferencia(n, Cero)             ⇒ n
 *   Diferencia(n, Sucesor(m))       ⇒ Antecesor(Diferencia(n, m))
 *   Diferencia(n, Antecesor(m))     ⇒ Sucesor(Diferencia(n, m))
 *
 *   Producto(n, Cero)                          ⇒ Cero
 *   Producto(n, Sucesor(m))                    ⇒ Suma(Producto(n, m), n)
 *   Producto(n, Antecesor(m))                  ⇒ Diferencia(Producto(n, m), n)
 */

int main(void)
{
    return 0;
}
