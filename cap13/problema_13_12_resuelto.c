/*
 * Problema 13.12 (resuelto) - Capítulo 13, "Problemas avanzados"
 * Páginas 302-303
 *
 * Enunciado:
 *   Elaborar un programa que lea desde teclado una expresión en notación
 *   infija y únicamente con los paréntesis mínimos necesarios para su
 *   correcta interpretación y genere el árbol de expresión correspondiente.
 *   El programa debe además recorrer el árbol y, como resultado de dicho
 *   recorrido, presentar por pantalla la expresión, en cualquier tipo de
 *   notación (infija, prefija o postfija). Por último debe efectuar su
 *   evaluación. Los posibles operadores son: +,-,*,/,^.
 *
 * El libro no da código C para este problema: la solución es solo el enunciado (y el análisis si lo hay); la solución está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: solución no incluida en el libro impreso; está en la página web del
 *   libro (página 303).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Las estructuras de datos auxiliares necesarias para resolver el problema serán una pila de caracteres donde almacenar los
 *  operadores y una pila para almacenar punteros a los nodos del árbol.
 *
 *     La expresión será leída de teclado mediante una variable de tipo cadena que almacenará caracteres alfanuméricos. Dichos
 * caracteres se irán analizando uno por uno y, según su valor, se les considerará operadores u operandos. Se supone que los ope-
 * randos se encuentran representados mediante letras mayúsculas, los operadores pueden ser +, -, *, / , potenciación ^ y que,
 * dado que la expresión se proporciona en notación infija, podrán aparecer en ella paréntesis de apertura y cierre. Para que se
 * pueda evaluar la expresión es necesario disponer de los valores numéricos de los operandos. El valor numérico de un ope-
 * rando se encuentra en la correspondiente posición del vector double operandos[26], de tal forma que si los operandos
 * son A, D, G, los valores se guardan en las posiciones: operandos[0], operandos[3], operandos[6] respectivamente.
 *     Los pasos para construir el árbol de expresiones fueron comentados en la pregunta teórica correspondiente. Allí se veía
 * que, para su construcción, era preciso comparar la prioridad de los operadores y considerar que un operador extrae de la pila
 * de operadores todos aquellos que encuentra con mayor o igual prioridad que él. También se comentó que el parénteis es un
 * caso especial, pues aunque tiene la mayor prioridad sólo se saca cuando aparece un paréntesis derecho. Esto se puede solu-
 * cionar considerando prioridades distintas para este operador segun esté dentro o fuera de la pila, así dentro de la pila se le
 * asigna el valor más bajo para que ningún otro operador lo pueda extraer y fuera de la pila el valor más alto para que tam-
 * poco él pueda extraer a ningún otro. Las prioridades para que todo esto se efectúe del modo adecuado se otorgan en las fun-
 *                                                                  ciones prioridadd y prioridadf que gestionan
 *      Operador             Prioridad             Prioridad        respectivamente la prioridad de los operadores dentro y fuera
 *                            dentro                 fuera          de la pila, es decir cuando se toma el operador de la expresión.
 *                                                                  Aunque el enunciado del problema sólo pide una de ellas, el
 *          '('                  -1                    5            programa recorrerá el árbol para presentar la expresión alma-
 *          '^'                   3                    4            cenada en los tres tipos de notaciones infija, prefija y postfija.
 *        '/','*'                 2                    2            La forma habitual de escribir operaciones aritméticas es
 *        '+','-'                1                     1            situando el operador entre sus dos operandos, la llamada nota-
 *                                                                  ción infija. Esta forma de notación obliga en muchas ocasio-
 *                                                                  nes a utilizar paréntesis para indicar el orden de evaluación.
 *                                                                  Estos paréntesis obligados son los únicos que proporcionará el
 * usuario cuando teclee la expresión. Para mostrar la expresión almacenada en el árbol en notación infija se necesitará efec-
 * tuar un recorrido en inorden y mandar escribir directamente los paréntesis en el lugar adecuado, si las prioridades que indi-
 * ca dicho recorrido difieren de las generales adoptadas por omisión.
 *    La notación en la que el operador se coloca delante de los dos operandos se denomina prefija o polaca (en honor del mate-
 * mático polaco que la estudió) y, en ella, no es necesario el uso de paréntesis al escribir la expresión, pues el orden en que se
 * van a realizar las operaciones está determinado por la posición de los operadores y operandos en la expresión. Coincide con
 * el recorrido del árbol en preorden.
 *     La notación postfija o polaca inversa coloca el operador a continuación de sus dos operandos. Efectuando un reco-
 * rrido postorden del árbol se obtiene la expresión en esta notación.
 *     La función evaluar, recursiva, opera el resultado de evaluar dos subexpresiones según las reglas establecidas en ope-
 * rar. El algoritmo de evaluación es aplicable para los operadores algebraicos binarios: +, -, *, / y potenciación (^).
 *
 * Codificación (En página Web del libro)
 */

int main(void)
{
    return 0;
}
