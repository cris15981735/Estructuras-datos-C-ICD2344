/*
 * Problema 12.3 (resuelto) - Capítulo 12, "Problemas avanzados"
 * Páginas 283-285
 *
 * Enunciado:
 *   Una tienda necesita un programa que le permita almacenar, borrar y
 *   consultar la siguiente información sobre los 100 artículos que puede
 *   vender: unidades, precio, identificación y fecha de caducidad. El
 *   programa deberá efectuar también la creación del archivo. Para mejorar
 *   el tiempo de acceso a los registros el archivo se construirá aplicando
 *   las técnicas hash y el direccionamiento por encadenamiento para resolver
 *   colisiones.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; la codificación está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 285).
 *
 * La Figura 12.2 (estructura multienlazada) no se transcribe; el texto
 *   extraído de ella queda incompleto.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * En este problema es necesario crear un vector con tantos elementos como valores pueda devolver la función hash utilizada.
 * Cada elemento del vector será un puntero a una lista enlazada, y cada lista enlazada almacenará las diversas posiciones donde
 * se han situado en el archivo de datos los registros a los que corresponde un determinado valor de función hash. Los regis-
 * tros, cuando se vayan añadiendo, se colocarán siempre en la primera dirección disponible del archivo. En la Figura 12.2
 * puede verse la estructura de datos necesaria.
 *
 *                                                V
 *                                             (vector)
 *
 *                                                                          PR
 *                                                                                              Si R es un registro con
 *                            V[hash(k)]   1
 *                                                                                              la clave k, hash (k)
 *                                                ....                                          será el número de lista
 *                                                                                              enlazada que conten-
 *                                                                                              drá la ubicación de
 *                                                                                              dicho registro (PR)
 *                                      m-1
 *
 *                                                   Figura 12.2. Estructura multienlazada.
 *
 *      Al añadir un registro R con clave k, éste se almacenará en la primera posición libre del archivo y, a continuación, se
 * colocará dicha posición en la lista V[hash(k)]. La posición que ocupa el registro R en el archivo de datos no guarda rela-
 * ción el valor devuelto por hash(k), pues, como se ha dicho, el registro se sitúa siempre en la primera posición libre del
 * archivo.
 *      La búsqueda de un registro R no es más que la búsqueda de un nodo en una lista enlazada. Con la función hash(k) se
 * obtendrá la lista que le corresponde, después se busca en dicha lista.
 *      La eliminación de un registro puede consistir en localizar, aplicando la función hash, su lista enlazada en el vector de
 * listas y, a continuación, eliminarlo de la misma. Es una baja lógica; físicamente se deja en el archivo.
 *      Al terminar se almacenará en un archivo auxiliar la información necesaria para poder reconstruir el vector de listas la
 * próxima vez que se necesite trabajar con el archivo. Este archivo tiene por tanto todos sus elementos de tipo entero. El pri-
 * mer registro es el número de direcciones hash. En el segundo registro se graba la siguiente posición libre del archivo de
 * datos, para así empezar a grabar a partir de ésta. El resto responden a esta secuencia: índice en el vector, número de regis-
 * tros de la lista y posición de cada registro en el archivo de datos. Repitiéndose esta secuencia por cada índice del vector, que
 * es lo mismo que decir por cada valor de la función hash. Siempre que el trabajo con el archivo de datos termina se sobres-
 * cribe este archivo auxiliar y siempre que el proceso se inicie hay que leerlo para reconstruir la estructura multienlazada.
 *      El campo clave es el identificador del artículo, consta de 5 dígitos. La función hash que se aplica responde a la técnica
 * de "mitad del cuadrado": una vez elevado al cuadrado el campo clave, la dirección hash se corresponde con los dos dígitos
 * centrales.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

int main(void)
{
    return 0;
}
