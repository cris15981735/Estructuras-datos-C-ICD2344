/*
 * Problema 7.10 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 162-163
 *
 * Enunciado:
 *   Definir la sintaxis y la semática del tipo abstracto lista de números
 *   enteros con las operaciones:
 *   ListaVacia: Crea la lista vacía. Esvacia: Informa si la lista está
 *   vacía. Insertar: Añade un número a la lista. Máximo: Da el mayor número
 *   de la lista. Mínimo: Da el menor número de la lista. QuitarMayor:
 *   Elimina el mayor elemento de la lista (una aparición). QuitarMenor:
 *   Elimina el menor elemento de la lista (una aparición).
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Los constructores son ListaVacia e Insertar.
 *
 *  Solución
 *
 *  TAD Lista (VALORES: números enteros;
 *              OPERACIONES: Listavacía, Esvacía, Insertar,                    Maximo, Minimo,
 *                           QuitarMayor, QuitarMenor)
 *
 *  Sintaxis:
 *    *ListaVacia                                → Lista
 *    EsVacia(Lista)                             → Boolean
 *    *Insertar(Lista, Entero)                   → Lista
 *    Maximo(Lista)                              → Entero
 *    Minimo(Lista)                              → Entero
 *
 *   QuitarMayor(Lista)                        → Lista
 *   QuitarMenor(Lista)                        → Lista
 *
 * Semántica: Para todo L de tipo Lista; para todo n de tipo entero
 *   EsVacia(ListaVacia)              ⇒ True
 *   EsvaVacia(Insertar(L, n))        ⇒ False
 *   Maximo(ListaVacia)               ⇒ Error
 *   Maximo(Insertar(L, n))           ⇒ si EsVacia(L) entonces
 *                                          n
 *                                       si_no
 *                                          si n > Maximo(L) entonces
 *                                              n
 *                                           si_no
 *                                                 Maximo(L)
 *                                          fin_si
 *                                       fin_si
 *   Minimo(ListaVacia)               ⇒ Error
 *   Minimo(Insertar(L, n))           ⇒ si EsVacia(L) entonces
 *                                          n
 *                                       si_no
 *                                          si n < Minimo(L) entonces
 *                                              n
 *                                           si_no
 *                                              minimo(L)
 *                                           fin_si
 *                                      fin_si
 *   QuitarMayor(ListaVacia)          ⇒ Error
 *   QuitarMayor(Insertar(L, n))      ⇒ si n ≥ Máximo(L) entonces
 *                                          L
 *                                       si_no
 *                                          Insertar(QuitarMayor((L), n)
 *                                       fin_si
 *   QuitarMenor(ListaVacia)          ⇒ Error
 *   QuitarMenor(Insertar(L, n))      ⇒ si n ≤ Minimo(L) entonces
 *                                          L
 *                                       si_no
 *                                          Insertar(Quitarmenor((L), n)
 *                                       fin_si
 */

int main(void)
{
    return 0;
}
