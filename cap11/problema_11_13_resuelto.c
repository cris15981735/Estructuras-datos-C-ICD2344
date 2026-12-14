/*
 * Problema 11.13 (resuelto) - Capítulo 11, "Problemas avanzados"
 * Páginas 267-268
 *
 * Enunciado:
 *   Se dispone de un sistema de computación que funciona de la siguiente
 *   forma: existen 2 niveles de prioridad (1,2). A cada nivel N la CPU le
 *   asigna un tiempo de 2 y 1 unidades de tiempo respectivamente. La CPU va
 *   eligiendo alternativamente trabajos de cada nivel, lógicamente siempre
 *   que existan trabajos. En cada nivel ocurre la siguiente situación. Si un
 *   trabajo no termina con el tiempo asignado, es el último trabajo de los
 *   que han llegado a ese nivel que se le vuelve a dar servicio. Se trata de
 *   realizar una emulación del sistema dando la orden de finalización de los
 *   trabajos para un conjunto de trabajos que se encuentran almacenados en
 *   un archivo de texto DATOS.DAT. Cada línea del archivo tiene la siguiente
 *   información: Nª_TRABAJO HORA_LLEGADA TIEMPO_CPU NIVEL Cada uno de los
 *   datos es entero. HORA_LLEGADA, son los segundos transcurridos desde que
 *   se encendió el sistema. TIEMPO_CPU, tiempo necesario para su computación
 *   en segundos. NIVEL, toma los valores 1,2. El archivo se encuentra
 *   ordenado de modo ascendente por el valor de HORA_LLEGADA. El archivo
 *   cabe en memoria central. No existen dos trabajos distintos que lleguen a
 *   la misma hora.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; la codificación está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 268).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se usan como estructuras de datos fundamentales:
 *
 * • Dos colas de prioridad implementadas cada una de ellas con listas enlazadas ordenadas.
 * • Un array (arreglo) de tiempos que indica los tiempos de CPU de cada uno de los niveles de prioridad.
 *
 * La solución presentada se ha estructurado con las siguientes funciones:
 *
 * • InsertarNivel, coloca los datos de un registro en la cola de prioridad correspondiente. La prioridad viene dada por el
 *   campo HoraActual.
 * • SacarDeCola, extrae el primer dato de la cola de prioridad correspondiente.
 * • inicializar, lee el archivo e inserta los datos en las colas de prioridades.
 * • Cogertrabajo, toma el primer trabajo de la cola de prioridad correspondiente, actualiza el reloj del sistema, y dependiendo
 *   de que el tiempo que reste al trabajo sea mayor que el tiempo asignado de CPU inserta el trabajo en la cola de prioridad o
 *   no lo hace, por supuesto después de haber actualizado el campo TiempoResta y HoraActual en el primer caso.
 * • ElegirNivel, decide a qué nivel le corresponde tomar el trabajo, teniendo en cuenta todas las posibilidades.
 *
 * El programa principal inicializa los datos con el archivo, elige el nivel del que sale el primer trabajo, inicializa el reloj del
 * sistema y los tiempos de CPU asignado a cada uno de los niveles. Posteriormente realiza un bucle controlado por el fin de
 * datos en las colas de prioridad en el que llama a los módulos CogerTrabajo y ElegirNivel.
 *
 * Codificación (En página web del libro)
 */

int main(void)
{
    return 0;
}
