/*
 * Problema 7.11 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 163-164
 *
 * Enunciado:
 *   Definir el TAD cadena como secuencia de caracteres, con las siguientes
 *   operaciones definidas sobre ella:
 *   CadenaVacia : Crea la cadena vacía. Poner: Añade un carácter al final de
 *   la cadena. Esvacia: Decide si una cadena está vacía. Longitud: Nos da la
 *   longitud de una cadena. Concatenar: Nos devuelve una cadena resultado de
 *   la concatenación de otras dos. Borrarcar: Elimina de la cadena todas las
 *   aparciones del carácter. CaracterN: Nos da el carácter que se encuentra
 *   en la posición indicada.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: la sintaxis da Esvacia(Cadena) -> Cadena; debería ser ->
 *   Boolean. Se transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Los constructores serán CadenaVacia, y Poner. Se supone definidos los tipos Abstractos de Datos: Natural, con la cons-
 * tante Cero y la función Sucesor, y Boolean con las constantes True y False.
 *
 *  Solución
 *
 *  TAD Cadena(VALORES: Caracter;
 *              OPERACIONES: Cadenavacia, Poner, Esvacia, Longitud, Concatenar,
 *                           Borrarcar, CaracterN)
 *
 *  Sintaxis:
 *    *CadenaVacia                                     → Cadena
 *    *Poner(Cadena, Carácter)                         → Cadena
 *    Esvacia(Cadena)                                  → Cadena
 *    Longitud(Cadena)                                 → Entero
 *    CaracterN(cadena,Entero)                         → Caracter
 *    Concatenar(Cadena,Cadena)                        → Cadena
 *    Borrarcar(Cadena, Carácter)                      → Cadena
 *
 *  Semántica: Para todo cad, cad1 de tipo Cadena; para todo c, c1 de tipo carácter; para
 *             todo n de tipo Natural
 *
 *    Esvacia(cadenavacia)                             ⇒ True
 *    Esvacia (Poner(cad, c))                          ⇒ False
 *    Longitud(CadenaVacia)                            ⇒ Cero
 *    Longitud(Poner(cad, c))                          ⇒ Sucesor(Longitud(cad))
 *    Concatenar(cad, CadenaVacia)                     ⇒ cad
 *    Concatenar(cad, Poner(cad1, c))                  ⇒ Poner(Concatenar(cad, cad1), c)
 *    CaracterN(CadenaVacia, n)                        ⇒ nulo
 *    CaracterN(Poner(cad, c), cero)                   ⇒ nulo
 *    CaracterN(poner(cad, c), n)                      ⇒ si Longitud(cad) = n entonces
 *                                                          c
 *                                                       si_no
 *                                                          si (longitud(cad) < n entonces
 *                                                             nulo
 *                                                          si_no
 *                                                              CaracterN(cad, n)
 *                                                          fin_si
 *                                                       fin_si
 *    BorrarCar(CadenaVacia, c)                        ⇒ CadenaVacia
 *    BorrarCar(Poner(cad, c), c1))                    ⇒ si c = c1 entonces
 *                                                          BorrarCar(cad, c1)
 *                                                       si_no
 *                                                          poner(BorrarCar(cad, c1), c)
 *                                                       fin_si
 */

int main(void)
{
    return 0;
}
