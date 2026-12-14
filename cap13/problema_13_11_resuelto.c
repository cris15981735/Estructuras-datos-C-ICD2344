/*
 * Problema 13.11 (resuelto) - Capítulo 13, "Problemas básicos"
 * Página 302
 *
 * Enunciado:
 *   Escriba un pseudocódigo que efectúe el recorrido inorden de un árbol de
 *   forma iterativa.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Implementacion de los recorridos de forma iterativa:
 * Para implementar el recorrido de un árbol binario en forma no recursiva resulta necesario el uso de estructuras auxiliares,
 * una pila en el caso de los recorridos en profundidad y una cola para el recorrido en anchura, donde se almacenarán punteros
 * a los diversos nodos del árbol.
 *
 * tipo
 *   puntero_a NodoPilaArboles: PilaArboles
 *   registro: NodoPilaArboles
 *      Arbol: info
 *      PilaArboles: sig
 *   fin_registro
 *
 * procedimiento EnOrdenIterativo(E Arbol: A)
 *   var
 *     PilaArboles: p
 *     Arbol: b
 *   inicio
 *     InicializarPila(p)
 *     b ← A
 *     repetir
 *        mientras <no se alcance el final de la rama izquierda
 *                                  que parte del nodo apuntado por b> hacer
 *          <guardar en la pila los hijos izquierdos que vayan apareciendo en cada
 *               subárbol, comenzando por el propio b>
 *        fin_mientras
 *        si no VaciaPila(p) entonces
 *          <se desapila un elemento y se le asigna al puntero b, escribiéndose la
 *          información apuntada por él>
 *          <se traslada b para que apunte a su propio hijo derecho>
 *        fin_si
 *   hasta_que VaciaPila(p) and vacio(b)
 * fin_procedimiento
 */

int main(void)
{
    return 0;
}
