/*
 * Ejercicio de examen 1.3 (resuelto) - "Ejercicios de examen" (final del libro)
 * Páginas 435-436
 *
 * Enunciado:
 *   Suponga que dispone de una colección de productos químicos y una serie
 *   de cajas con capacidad suficiente para almacenarlos; no obstante,
 *   algunos de estos productos, pueden originar violentas reacciones cuando
 *   se guardan juntos, por lo que los denominaremos incompatibles. Diseñar
 *   un algoritmo que permita mediante "bactracking" determinar el mínimo
 *   número de cajas necesarias para almacenar los mencionados productos
 *   teniendo en cuenta que sólo se almacenarán en la misma caja los que sean
 *   compatibles.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 436).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Para resolver el problema se supone que el máximo número de productos y de cajas es 10.
 *
 * • Las incompatibilidades entre unos productos y otros se representarán mediante una matriz, donde filas y columnas repre-
 *   sentan los productos de tal manera que si un producto i es incompatible con otro j, la celda correspondiente de la matriz
 *   almacenará verdad y cuando sean compatibles almacenará falso
 * • La solución será almacenada en un registro con dos campos, uno de tipo array con tantos elementos como productos donde se
 *   guardará la caja correspondiente a cada producto, y otro de tipo entero donde se almacenará el número máximo de cajas.
 * • El problema se divide en pasos, donde se considera cada uno de los productos y en cada paso se analizan las distintas posibili-
 *   dades. Las posibilidades para un determinado producto i son las distintas cajas. La función aceptable, se encarga de decidir
 *   si es posible guardar el producto i en una determinada caja. Será factible si la caja es distinta de la que tengan todos productos
 *   incompatibles con él, en cuyo caso se anota, es decir se asigna al producto su caja (borrar anotación, es marcarlo como sin caja).
 *   La función Distinta, se encarga de decidir si la caja en la que se va a almacenar un producto es una nueva caja, es decir una
 *   caja donde aun no se ha almacenado nada, por tanto el número de cajas necesarias para almacenar los productos se incremen-
 *   tará en una unidad. Para encontrar la solución óptima hay que hallar todas las soluciones, es decir todas formas de almacena-
 *   miento posibles sin que ocurran reacciones peligrosas, y quedarse con aquella que requiera un menor número de cajas.
 * • Otras funciones interesantes son, la función inicializar, encargada de almacenar la información sobre productos incom-
 *   patibles, así como inicializar una solución cuyo número de cajas sea infinito y la función EscribeSolución, que escribe
 *   la solución óptima.
 *
 * Codificación (Ver página web del libro)
 */

int main(void)
{
    return 0;
}
