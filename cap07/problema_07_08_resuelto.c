/*
 * Problema 7.8 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 159-161
 *
 * Enunciado:
 *   Construir el TAD Conjunto como colección de elementos, no ordenados sin
 *   repetición con los constructores ConjuntoVacio, Anade y las operaciones
 *   Borra, EsVacío, Pertenece, Unión, Intersección, Diferencia,
 *   DiferenciaSimétrica, Igual, Incluido, Cardinal.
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
 * Dado que pueden añadirse varias copias de un mismo elemento al conjunto y el conjunto resultante es el mismo, hay que
 * definir ecuaciones entre los constructores que expresen esta propiedad. Además, puesto que hay que comparar elementos del
 * conjunto es necesario tener una función Iguales entre los elementos del conjunto que cumpla las propiedades reflexiva,
 * simétrica y transitiva (consultar ejercicio 7.2). Para la especificación de las operaciones se supone definido el Tipo Abstracto
 * de Datos Natural con la función Sucesor.
 *
 * El significado de las diferentes operaciones es:
 *
 *   ConjuntoVacio: Crea el conjunto vacío.
 *   Anade: Añade un elemento a un conjunto.
 *   Borra: Elimina un elemento de un conjunto.
 *   Esvacío: Decide si un conjunto es vacío.
 *   Pertenece: Decide si un elemento está en un conjunto.
 *   Unión: Da la unión de dos conjuntos.
 *   Intersección: Da la intersección de dos conjuntos.
 *   Diferencia: Da la diferencia de dos conjuntos.
 *   DiferenciaSimétrica: Da la diferencia simétrica de dos conjuntos: elementos de ambos conjuntos excepto los elemen-
 *   tos comunes.
 *   Igual: Decide si dos conjuntos son iguales.
 *   Incluido: Decide si un conjunto está incluido en otro.
 *   Cardinal: Indica el número de elementos que tiene un conjunto.
 *
 * Solución
 *
 * TAD Conjunto(VALORES: Conjunto de elementos sin repetición;
 *              OPERACIONES: ConjuntoVacio, Anade, Borra, EsVacío, Pertenece, Unión,
 *                            Intersección, Diferencia, DiferenciaSimétrica, Igual,
 *                            Incluido, Cardinal)
 *
 * Sintaxis:
 *   *ConjuntoVacio                          → Conjunto
 *   *Anade(Conjunto, elemento)              → Conjunto
 *   Borra(Conjunto, Elemento)               → Conjunto
 *   Esvacío(Conjunto)                       → Bolean
 *   Pertenece(Conjunto, elemento)           → Boolean
 *   Unión(Conjunto, Conjunto)               → Conjunto
 *   Intersección(Conjunto, Conjunto)        → Conjunto
 *   Diferencia(Conjunto, Conjunto           → Conjunto
 *   DiferenciaSimétrica(Conjunto, Conjunto) → Conjunto
 *   Igual(Conjunto, Conjunto)               → Boolean
 *   Incluido(Conjunto, Conjuto)             → Boolean
 *   Cardinal(Conjunto)                      → Natural
 *
 * Semántica: Para todo e, e1 de tipo elemento y todo C, D de tipo Conjunto
 *   Anade(Anade(C, e), e)                  ⇒ Anade(C, e)
 *   Anade(Anade(C, e), e1)                 ⇒ Anade(Anade(C, e1), e)
 *   Borra(ConjuntoVacío, e)                ⇒ ConjuntoVacio
 *   Borra(Anade(C, e1), e)                 ⇒
 *                                             si Iguales(e, e1) entonces
 *                                                  Borra(C, e)
 *                                             si_no
 *                                                  Anade(Borra(C, e),e1)
 *                                             fin_si
 *   EsVacio(ConjuntoVacio)                 ⇒ True
 *   Esvacio(Anade(C, e))                   ⇒ False
 *   Pertenece(ConjuntoVacío, e)            ⇒ false
 *   Pertenece(Anade(C,e1),e)               ⇒
 *                                             si Iguales(e, e1) entonces
 *                                                  True
 *                                             si_no
 *                                                  Pertenece(C, e)
 *                                             fin_si
 *   Unión(ConjuntoVacio, C)                ⇒ C
 *   Unión(anade(C, e), D)                  ⇒ Anade(unión(C, D), e)
 *   Intersección(ConjuntoVacio, C)         ⇒ ConjuntoVacio
 *   Intersección(Anade(C, e), D)           ⇒
 *                                          si Pertenece(D, e) entonces
 *                                              Anade(Intersección(C, D), e)
 *                                          si_no
 *                                              Intersección(C, D)
 *                                          fin_si
 *   Diferencia(C, ConjuntoVacio)           ⇒ C
 *   Diferencia(Anade(C, e), D)             ⇒
 *                                          si Pertenece(D, e) entonces
 *                                              Diferencia(C, D)
 *                                          si_no
 *                                              Anade(Diferencia(C, D), e)
 *                                          fin_si
 *   DiferenciaSimétrica(C, D)              ⇒     Diferencia(Unión(C,D), Intersección(C,D))
 *   Igual(C, D)                            ⇒
 *                si Union(Diferencia(C, D), Diferencia(D, C)) es ConjuntoVacio entonces
 *                   True
 *
 *                si_no
 *                   False
 *                fin_si
 *   Incluido(C, D)                          ⇒
 *                si Diferencia(C, D) es ConjuntoVacio entonces
 *                   True
 *                si_no
 *                   False
 *                fin_si
 *   Cardinal(ConjutoVacio)                  ⇒ Cero
 *   Cardinal(Anade(C, e))                   ⇒
 *                                              si Pertenece(C, e) entonces
 *                                                 Cardinal(C)
 *                                              si_no
 *                                                 Sucesor(Cardinal(C))
 *                                              fin_si
 */

int main(void)
{
    return 0;
}
