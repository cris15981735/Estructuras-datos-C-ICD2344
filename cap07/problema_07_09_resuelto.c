/*
 * Problema 7.9 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 161-162
 *
 * Enunciado:
 *   Construir el TAD Bolsa como colección de elementos, no ordenados con
 *   repetición con los constructores Bolsavacia, Añadir y las operaciones
 *   Esvacia, Esta, Cuantos, Union, Total.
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
 * Si los constructores son BolsaVacía y Añadir y Sucesor hay que expresar todas las operaciones en función de ellos. Tal y
 * como ocurre en el TAD Conjunto se necesitará una función Igual entre elementos que cumpla las propiedades reflexiva,
 * simétrica y transitiva.
 *
 * El significado de las distintas operaciones es:
 *
 *   BolsaVacia: Crea una bolsa sin ningún elemento.
 *   EsVacia: Decide si una bolsa está vacía.
 *   Anadir: Añade un elemento a una bolsa.
 *   Esta: Decide si un elemento se encuentra dentro de una bolsa.
 *   Cuantos: Indica la cantidad de veces que está repetido un elemento.
 *   Total: Indica el cardinal de la bolsa.
 *   Union: Construye la bolsa unión de dos bolsas.
 *   Intersecion: Construye la bolsa interseción de dos bolsas.
 *
 * Solución
 *
 * TAD Bolsa(VALORES: bolsa de Elementos ordenados que pueden repetirse;
 *          OPERACIONES: BolsaVacia, EsVacia, Añadir, Esta, Cuantos, Union, Total,
 *                       Intersecion)
 *
 * Sintaxis:
 *   *BolsaVacia                                 → Bolsa
 *   EsVacia(Bolsa)                              → Boolean
 *   *Añadir(Bolsa, Elemento)                    → Bolsa
 *   Esta(Bolsa, Elemento)                       → Boolean
 *   Cuantos(Bolsa, Elemento)                    → Natural
 *   Total(Bolsa)                                → Natural
 *   Union(Bolsa, Bolsa)                         → Bolsa
 *   Intersecion(Bolsa, Bolsa)                   → Bolsa
 *
 * Semántica: Sean B, C de tipo Bolsa; e, e1 de tipo elemento
 *   Anadir(Añadir(B, e), e1)         ⇒ Anadir(añadir(B, e1),e )
 *   EsVacia(BolsaVacia)              ⇒ True
 *   EsVacia(Añadir(B, e))            ⇒ False
 *   Esta(BolsaVacia, e)              ⇒ False
 *   Esta(Añadir(B, e), e1)           ⇒ si IguaI(e, e1) entonces
 *                                          True
 *                                        si_no
 *                                          Esta(B, e1)
 *                                        fin_si
 *   Cuantos(BolsaVacia, e)           ⇒ Cero
 *   Cuantos(Añadir(B, e), e1)        ⇒ si Igual(e, e1) entonces
 *                                          Sucesor(Cuantos(B, e1))
 *                                       si_no
 *                                          Cuantos(B, e1)
 *                                       fin_si
 *   Total(BolsaVacia)                ⇒ Cero
 *   Total(Añadir(B, e))              ⇒ Sucesor(Total(B))
 *   Union(B, BolsaVacia)             ⇒ B
 *   Union(B, Anadir(C,e))            ⇒ Anadir(Union(B, C), e)
 *   Intersecion(B, BolsaVacia)       ⇒ BolsaVacia
 *   Intersecion(B, Añadir(C, e))     ⇒ si esta(B, e)) entonces
 *                                          Anadir(Interscion(B, C), e)
 *                                       si_no
 *                                          Intersecion(B, C)
 *                                       fin_si
 */

int main(void)
{
    return 0;
}
