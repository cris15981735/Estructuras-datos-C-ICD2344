/*
 * Problema 14.6 (resuelto) - Capítulo 14, "Problemas de seguimiento"
 * Página 331
 *
 * Enunciado (enunciado reescrito):
 *   Determinar cuáles de los siguientes árboles de búsqueda binaria son AVL. En
 *   el caso de que no lo sean encuentre todos los nodos que violen los
 *   requerimientos de AVL.
 *   [Figura con tres árboles, transcrita:]
 *   a) 50(40(30(10,20),-),80(60,90))
 *   b) 100(50(-,80(60(-,70(65,-)),-)),-)
 *   c) 100(50(30,40),150(120(130,140(-,145)),160))
 *
 * El libro no da código C para este problema: la solución es una frase; los árboles están en una figura.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: los tres árboles de la figura (página 331) se
 *   transcriben en la notación raíz(izquierdo,derecho), con "-" para un
 *   subárbol vacío.
 *
 * OBSERVACIÓN: el libro dice "Se marcaron con * los que hacen que no sean
 *   AVL", pero en la figura no aparece ningún asterisco.
 *
 * AÑADIDO (no está en el libro), calculando las alturas: a) viola el 40
 *   (izquierdo de altura 2, derecho vacío); b) violan 100, 50, 80 y 60; c)
 *   violan 150 (alturas 3 y 1) y 100 (alturas 2 y 4).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Se marcaron con * los que hacen que no sean AVL.
 */

int main(void)
{
    return 0;
}
