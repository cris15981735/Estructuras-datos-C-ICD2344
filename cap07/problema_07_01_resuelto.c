/*
 * Problema 7.1 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Página 154
 *
 * Enunciado:
 *   Construir el TAD Booleano con los constructores True y False y las
 *   operaciones Not, And, Or, Implica y SiysoloSi.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: la ecuación "SiysoloSi(False, True) => True" es un error del
 *   libro: el bicondicional de falso y verdadero es False. Se transcribe tal
 *   cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Si los constructores son True y False, hay que expresar todas las operaciones en funcion de ellos, por lo tanto tendrán el
 * aspecto de una tabla de verdad.
 *
 * Solución
 *
 * TAD Boolean(VALORES: True, False;
 *             OPERACIONES: Not, And, Or, Implica, SiysoloSi)
 * Sintaxis:
 *   *True                       → Boolean
 *   *False                      → Boolean
 *   Not(Boolean)                → Boolean
 *   And(Boolean, Boolean)       → Boolean
 *   Or(Boolean, Boolean)        → Boolean
 *   Implica(Boolean, Boolean)   → Boolean
 *   SiysoloSi(Boolean, Boolean) → Boolean
 *
 * Semántica: para todo e de tipo Boolean
 *   Not(True)                 ⇒ False
 *   Not(False)                ⇒ True
 *   And(e, True)              ⇒ e
 *   And(e, False)             ⇒ False
 *   Or(e, True)               ⇒ True
 *   Or(e, False)              ⇒ e
 *   Implica(True, e)          ⇒ e
 *   Implica(False, e)         ⇒ True
 *   SiysoloSi(True, True)     ⇒ True
 *   SiysoloSi(False, False)   ⇒ True
 *   SiysoloSi(True, False)    ⇒ False
 *   SiysoloSi(False, True)    ⇒ True
 */

int main(void)
{
    return 0;
}
