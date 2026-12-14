/*
 * Ejercicio de examen 1.2 (resuelto) - "Ejercicios de examen" (final del libro)
 * Páginas 433-435
 *
 * Enunciado:
 *   1.2. Utilizar el método de las aproximaciones sucesivas para resolver el
 *   problema del juego de la vida de Conway. Este problema consiste en
 *   imaginar una rejilla rectangular en la que cada una de sus casillas
 *   puede estar ocupada o no por un microorganismo vivo y, siguiendo las
 *   reglas de reproducción y muerte para los microorganismos que se
 *   indicarán a continuación, averiguar el estado de la población al cabo de
 *   un cierto número de generaciones. Las leyes para la reproducción y
 *   muerte de los microorganismos son:
 *   • Si en una celda hay un microorganismo vivo y a su alrededor sólo hay
 *   otro vivo o ninguno, muere de soledad. • Los que tienen dos vecinos se
 *   mantienen como están. • En las celdas con 3 vecinos nace un
 *   microorganismo en la próxima generación. • En aquellas que tengan 4, 5,
 *   6, 7 u 8 vecinos el ser vivo que hubiera en ellas muere por
 *   hacinamiento. • Todos los nacimientos y muertes tienen lugar al mismo
 *   tiempo.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 435).
 *
 * TODO: las figuras de ejemplo (mapas y tablas, páginas 433-434) no se
 *   transcriben; quedan marcadas en el texto.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Para resolver el ejercicio se puede utilizar un array cuyas celdas se marquen con el valor vivo (celda con microorganismo
 *  vivo) o muerto (celda en la que no existe microorganismo). En cada generación se recorrerán para cada una de las celdas
 *  todas las que la rodean y se contarán las vivas, si el número de vivas existentes a su alrededor es 2 se deja la celda como
 *  está, si es tres se marca como viva y en los demás casos se marca como muerta. Las marcas se efectúan en un array auxi-
 *  liar, Nuevo Mapa, que posteriormente se vuelca sobre el original.
 *
 * [Figura: ejemplo de MAPA y de NUEVO MAPA. TODO: figura no transcrita (página 433).]
 *
 * El planteamiento general podría ser
 *
 * Inicio
 *     <Leer mapa y número de generaciones>
 *     <Escribir el mapa>
 *     desde <la 1ª> hasta <la última generación> hacer
 *       desde <la 1ª> hasta <la última celda> hacer
 *       / * este bucle se traducirá en dos, uno que recorre las filas y otro que recorre las
 *       columnas * /
 *       <Calcular vecinos de una celda visitando las que la rodean. Hay que tener en cuenta que cada
 *       celda está rodeada por otras 8 excepto las situadas en posiciones extremas de la tabla>
 *       <Asignar valores al nuevo mapa>
 *     fin_desde
 *     <Asignar el nuevo mapa al mapa>
 *     <Escribir el mapa>
 *   fin_desde
 * fin
 *
 * Este método no es muy bueno pues obliga a recorridos innecesarios, ya que, en las sucesivas generaciones, el número de
 * vecinos sólo cambia en las celdas situadas alrededor de otras en las que nacen o mueren microorganismos. Resulta por tanto
 * más eficaz el siguiente planteamiento:
 *
 * [Figura: MAPA, tabla auxiliar NÚMERO DE VECINOS, LISTA DE VIVOS, LISTA DE MUERTOS,
 * SIGUIENTES VIVOS y SIGUIENTES MUERTOS, con la nota: "Variables con estructura análoga,
 * inicialmente vacías. Almacenarán las celdas donde deben nacer o morir microorganismos en la
 * siguiente generación". TODO: figura no transcrita (página 434).]
 *
 *  inicio
 *  <Leer el número de generaciones>
 *  <Leer el mapa y obtener y almacenar el número de vecinos de cada celda>
 *  <Almacenar las celdas sin microorganismos cuyo número de vecinos sea 3 en una lista de vivos(cel-
 *  das que contendrán vivos) y las que tienen microorganismos vivos con un número de vecinos infe-
 *  rior a 2 o superior a 3 en una lista de muertos(celdas que contendrán muertos)>
 *  <Escribir el mapa>
 *  desde <la 1ª generación> hasta <la última> hacer
 *      <Recorrer la lista de vivos creando microorganismos en aquellas celdas del mapa que no los
 *      tenían ya y cuyo número de vecinos es 3. Quitar de la lista de vivos las repeticiones>
 *      <Recorrer la lista de muertos destruyendo en el mapa aquellos que están vivos y les
 *      corresponde morir por tener un número de vecinos inferior a 2 o superior a 3. Quitar de la
 *      lista de muertos las repeticiones>
 *      <Escribir el mapa>
 *      <Sumar vecinos alrededor de las casillas reflejadas en la lista de vivos y añadir las que
 *      alcancen 3 vecinos a una lista de siguientes vivos y las que adquieran 4 a otra de
 *      siguientes muertos>
 *      <Sustraer vecinos alrededor de las casillas reflejadas en la lista de muertos y añadir las
 *      que obtengan 3 vecinos a la lista de siguientes vivos y las que se queden con 1 a la de
 *      siguientes muertos>
 *      <Copiar siguientes vivos en la lista de vivos>
 *      <Copiar siguientes muertos en la lista de muertos>
 *    fin_desde
 *  fin
 *
 *  Codificación (Se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
