/*
 * Problema 7.2 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Páginas 154-155
 *
 * Enunciado:
 *   Construir el TAD Booleano con los constructores True y Not y las
 *   operaciones, And, Or, Implica y SiySoloSi.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Si los constructores son True y Not, hay que añadir ecuaciones entre constructores. Ya que la expresión de False puede ser
 * False= Not (True) = Not(Not(Not(True)))...
 *
 * Solución
 *
 * TAD Boolean(VALORES: True, False;
 *              OPERACIONES: Not, And, Or, Implica, SiysoloSi)
 *
 * Sintaxis:
 *   *True                              → Boolean
 *   *Not(Boolean)                      → Boolean
 *   And(Boolean, Boolean)              → Boolean
 *
 *   Or(Boolean, Boolean)        → Boolean
 *   Implica(Boolean, Boolean)   → Boolean
 *   SiysoloSi(Boolean, Boolean) → Boolean
 *
 * Semántica:
 *   Not(True)                             ⇒ False
 *   Not(Not(e))                           ⇒ e
 *   And(e, True)                          ⇒ e
 *   And(e, Not(True))                     ⇒ False
 *   Or(e, True)                           ⇒ True
 *   Or(e, Not(True))                      ⇒ e
 *   Implica(e, e1)                        ⇒ Or(Not(e), e1)
 *   Siysolosi(e, e1)                      ⇒ And(Implica(e, e1), Implica(e1, e))
 */

int main(void)
{
    return 0;
}
