/*
 * Problema 7.5 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Página 157
 *
 * Enunciado:
 *   Añadir al TAD Natural del ejercicio anterior las operaciones
 *   Divisiónentera, Módulo.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: en Modulo(Sucesor(m), n), cuando Sucesor(m) < n el resto es
 *   Sucesor(m), no n como pone el libro (ej.: Modulo(2, 3) = 2). Se
 *   transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis del problema
 *
 * La función DivisiónEntera encuentra la división entera entre dos naturales. DivisionEntera(7,3) es 2
 * La función Módulo da el resto de la división entera entre dos naturales. Modulo(7,3) es 1.
 *
 * Solución
 *
 * Sintaxis:
 *   Divisiónentera(Natural, Natural)           → Natural
 *   Módulo(Natural, Natural)                   → Natural
 *
 * Semántica: para todo n, m de tipo natural
 *   DivisiónEntera(n, Cero)           ⇒ Error
 *   DivisiónEntera(Cero, Sucesor(n)) ⇒ Cero
 *   DivisionEntera(Sucesor(m), n)     ⇒
 *                 si Menor(Sucesor(m), n) entonces
 *                     Cero
 *                 si_no
 *                    Sucesor(DivisionEntera(Diferencia(Sucesor(m), n), n))
 *                 fin_si
 *   Modulo(n, Cero)                   ⇒ Error
 *   Modulo(Cero, Sucesor(n))          ⇒ Cero
 *   Modulo(Sucesor(m), n)             ⇒
 *                 si Menor(Sucesor(m), n) entonces
 *                    n
 *                 si_no
 *                    Modulo(Diferencia(Sucesor(m), n), n)
 *                 fin_si
 */

int main(void)
{
    return 0;
}
