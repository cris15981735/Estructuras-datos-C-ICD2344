/*
 * Problema 11.7 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 257-258
 *
 * Enunciado:
 *   Implementar una Bicola en un array circular que pueda almacenar un
 *   máximo de 99 elementos.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; la codificación está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 258).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se define en primer lugar una constante MAXIMO que tendrá el valor máximo de elementos (100-1) que podrá contener la
 * bicola. Se define la bicola como una estructura cuyos campos (miembros) serán las variables enteras frente que apuntará
 * al primer elemento de la bicola y final que apuntará al último elemento de la bicola. Los datos de la bicola se almacenará
 *
 * en el miembro de la estructura A definido como un array de elementos. A continuación se implementan las operaciones defi-
 * nidas en el problema 11.4. Además, se usan las funciones siguientes:
 *
 * • ant. Es una función auxiliar que permite poner en círculo los miembros del array, haciendo que el siguiente de la posición
 *   MÁXIMO-1 sea la posición 0, pero retrocediendo hacia atrás.
 * • AnadeBiF . Añade un elemento a la bicola por el final. Para hacerlo comprobar que la bicola no esté llena, y en caso
 *   afirmativo, pone en frente el anterior a frente, para posteriormente poner en el array A en la posición final el ele-
 *   mento.
 * • PrimeroBiF. Comprueba que la bicola no esté vacía, y en caso de que así sea retorna el elemento del array A almacenado
 *   en la posición apuntada por el final.
 * • BorrarBiF . Elimina el último elemento que entró en la bicola. Primeramente comprueba que la bicola no esté vacía en
 *   cuyo caso, pone en final el anterior de final.
 *
 * Codificación (En la página web del libro)
 */

int main(void)
{
    return 0;
}
