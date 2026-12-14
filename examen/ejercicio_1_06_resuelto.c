/*
 * Ejercicio de examen 1.6 (resuelto) - "Ejercicios de examen" (final del libro)
 * Página 440
 *
 * Enunciado:
 *   Diseñar un programa que genere la matriz de incidencia de un grafo a
 *   partir de la información almacenada en un archivo de texto. La
 *   información almacenada en las líneas de elementos del archivo de texto
 *   es: "Nodo Inicio" "Nodo Final" "Valor", por ejemplo:
 *   1 2 1k
 *   1 3 1k
 *   2 5 10k
 *   ..
 *   El archivo podrá tener además otras líneas de cabecera o comentarios,
 *   pero éstas nunca empezarán por un dígito. Se admite la posibilidad de
 *   que diferentes elementos conecten los mismos vértices, pero no la de
 *   elementos que conecten un vértice consigo mismo.
 *
 * El libro no da código C para este problema: la solución es solo el análisis; el código está en la página web del libro.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * TODO: código no incluido en el libro impreso; está en la página web del
 *   libro (página 440).
 *
 * TODO: el ejemplo de archivo que sigue a "supuesto un archivo similar al
 *   siguiente:" es una figura y no aparece en el texto extraído (página
 *   440).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * La matriz de incidencia tendrá una columna para cada elemento y una fila por nodo y, puesto que inicialmente se descono-
 * ce el número de filas y columnas, su creación se hará de forma dinámica. Las celdas tendrán un +1 si el elemento sale del
 * nodo y un -1 si llega. Las celdas con valor 0 indican que el elemento no tiene relacion con el nodo. Por ejemplo:
 *
 *            1(0-1)    2 (1-2)   3 (2-3)   4 (3-4)    5 (4-5)    6 (3-6)    7 (2-4)   8 (0-6)    9 (0-5)
 *   0           1          0        0         0           0         0          0         1          1
 *   1          -1          1        0         0           0         0          0         0          0
 *   2           0         -1        1         0           0          0          1        0           0
 *   3           0          0        -1         1          0          1          0         0          0
 *   4           0          0        0         -1          1         0          -1        0           0
 *   5           0          0        0         0          -1         0          0         0          -1
 *   6           0          0        0         0           0         -1          0        -1          0
 *
 * Respecto a la lectura de los datos, supuesto un archivo similar al siguiente:
 *
 * la lectura del archivo deberá reconocer las líneas con información de interés, esto es las líneas de elementos. El primer paso
 * será pues efectuar una lectura secuencial del archivo seleccionando las líneas adecuadas para encontrar el nodo de mayor
 * valor y contar el número de elementos. A continuación se crea la matriz y se vuelve a leer el archivo para asignar los valo-
 * res a las celdas.
 *
 * Codificación (Se encuentra en la página web del libro)
 */

int main(void)
{
    return 0;
}
