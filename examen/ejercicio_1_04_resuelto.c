/*
 * Ejercicio de examen 1.4 (resuelto) - "Ejercicios de examen" (final del libro)
 * Página 436
 *
 * Enunciado (enunciado reescrito):
 *   En "Futurlandia" se prevee una invasión extraterrestre; ante este
 *   peligro imagine el país como una matriz de 4 por 4 y utilice bactracking
 *   para determinar el mínimo número de soldados que serían necesarios para
 *   proteger el territorio. Las casillas que puede proteger cada soldado, en
 *   relación con el lugar en que está situado, se indican en el siguiente
 *   gráfico.
 *   [Gráfico con la leyenda "(1) Posición donde se encuentra situado el
 *   soldado". TODO: gráfico no transcrito (página 436).]
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 436).
 *
 * TODO: el gráfico del enunciado con las casillas que protege cada soldado
 *   no se transcribe (página 436): en el texto extraído solo se lee la
 *   leyenda "(1) Posición donde se encuentra situado el soldado".
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Para proteger todo el territorio una solución inmediata es colocar un soldado en cada casilla del tablero. Las estructuras de
 * datos y variables que usa el problema son:
 *
 * • Dos arrays unidimensionales paralelos a,b para guardar la información sobre las casillas que pueden proteger los solda-
 *   dos.
 * • Cuatro arrays bidimensionales h,h1,s,s1. El array h sirve para indicar el número de veces que ha sido protegida una
 *   casilla en la solución en curso. El array h1 sirve para guardar el óptimo hasta el momento. El array bidimensional s sirve
 *   para guardar el soldado asignado a una determinada casilla en la solución en curso. Si una casilla no tiene asignado sol-
 *   dado el valor de s será cero. La tabla s1 almacena la solución óptima hasta el momento.
 * • La variable p indica el número de casillas protegidas en la solución en curso. De tal maner que cuando p valga ncua =
 *   n*n se habrá obtenido una solución.
 * • La variable sold indica el número de soldados que se han colocado en la solución en curso, y la variable soldopt el núme-
 *   ro de soldados de la solución encontrada óptima hasta el momento.
 *
 * El programa se estructura en las siguientes funciones:
 *
 * 1. La función solución, escribe la solución encontrada.
 * 2. La función ensayarn resuelve recursivamente el problema. El parámetro sold indica el número de soldado que se va a
 *    poner en la solución en curso. Las posibilidades son todas las casillas del tablero. Es aceptable una posicón cuando el
 *    valor del array s es cero. A la hora de anotar hay que marcar en el array s el número de soldado, y marcar todas las posi-
 *    ciones que se protejan desde la posición del soldado en el array h, de tal manera que si hay alguna que sea marcada de
 *    nuevo, el contador p se debe incrementar en una unidad. Estaremos en una solución cuando el número de casillas prote-
 *    gidas sea todo el tablero, o lo que es lo mismo, cuando la variable p valga n*n = ncua. Cuando se encuentra una solu-
 *    cion hay que comprobar si es mejor que la óptima hallada hasta el momento.
 *
 * Codificación (se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
