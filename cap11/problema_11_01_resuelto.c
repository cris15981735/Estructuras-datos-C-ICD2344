/*
 * Problema 11.1 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 249-250
 *
 * Enunciado:
 *   Implementar una cola en un array circular que pueda almacenar un máximo
 *   de 99 elementos.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; la codificación está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 250).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se define en primer lugar una constante MAXIMO que tendrá el valor máximo de elementos (100-1) que podrá contener la
 * cola. Se define la cola como una estructura cuyos campos (miembros) serán las variables enteras frente que apuntará al pri-
 * mer elemento de la cola y final que apuntará al último elemento de la cola. Los datos de la cola se almacenarán en el miem-
 * bro de la estructura A definido como un array de elementos. Posteriormente se implementa las primitivas que son: VaciaC,
 * EsvaciaC, AnadeC, BorraC, PrimeroC. Además se implementan la función EstallenaC, de la siguiente forma:
 *
 * • VaciaC. Crea la cola vacía poniendo frente a 0 y final MAXIMO -1.
 * • sig. Es una función auxiliar que permite poner en círculo los miembros del array, haciendo que el siguiente de la posición
 *    MAXIMO-1 sea la posición 0.
 *
 * • EsvaciaC. Indica cuándo estará la cola vacía. Ocurre cuando el siguiente de final coincide con frente.
 * • EstallenaC. Si bien no es una primitiva básica de gestión de una cola al realizar la implementación con un array, hay
 *   que tenerla para prevenir posibles errores. Cada vez que se añade a la cola se llama a la función EstallenaC que decide
 *   si la cola está llena. Ocurre si el siguiente del siguiente de final coincide con frente.
 * • AnadeC . Añade un elemento a la cola. Para hacerlo comprueba que la cola no esté llena, y en caso afirmativo, pone en
 *   final el siguiente de final, para posteriormente poner en esa posición el elemento.
 * • PrimeroP. Comprueba que la cola no esté vacía, y en caso de que así sea retorna el elemento del array A almacenado en
 *   la posición apuntada por el frente.
 * • BorrarP . Elimina el primer elemento que entró en la cola. Primeramente comprueba que la cola no esté vacía en cuyo
 *   caso, pone en frente el siguiente de frente.
 *
 * Codificación (se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
