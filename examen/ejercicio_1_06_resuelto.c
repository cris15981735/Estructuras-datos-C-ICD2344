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
 * RECONSTRUIDA: el libro remite el código a su página web (página 440),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: archivo Arch.txt con el ejemplo de la captura del libro (sin la
 *   línea ".."); ejecutar desde la carpeta examen. Los nodos se numeran
 *   desde 0, como en la tabla del análisis.

 * El ejemplo de archivo de la página 440 (una captura de pantalla) se
 *   transcribe como texto.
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
 *   [Captura "Arch.txt - Bloc de notas" transcrita a texto. En la primera
 *    línea, lo que sigue al '*' parece "111", pero la captura no permite
 *    distinguirlo de "lll".]
 *
 *     *   111
 *     KKKK
 *     1 2 12k
 *     1 2 1k
 *     1 3 1k
 *     2 5 10k
 *     ..
 *
 * la lectura del archivo deberá reconocer las líneas con información de interés, esto es las líneas de elementos. El primer paso
 * será pues efectuar una lectura secuencial del archivo seleccionando las líneas adecuadas para encontrar el nodo de mayor
 * valor y contar el número de elementos. A continuación se crea la matriz y se vuelve a leer el archivo para asignar los valo-
 * res a las celdas.
 *
 * Codificación (Se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define LINEA 256              /* longitud máxima de una línea */

/* Lee una línea de elemento: "nodo_inicio nodo_final valor". Las demás
   líneas (cabeceras o comentarios) no empiezan por un dígito. Devuelve 1
   si la línea es de elemento y deja sus nodos en *ini y *fin. */
int LineaElemento(const char *s, int *ini, int *fin)
{
    return isdigit((unsigned char)s[0]) && sscanf(s, "%d %d", ini, fin) == 2;
}

int main(void)
{
    char nombre[LINEA], linea[LINEA];
    FILE *f;
    int ini, fin, nodos = 0, elementos = 0, e, i;
    int **m;                   /* matriz de incidencia: m[nodo][elemento] */
    int *desde, *hasta;        /* extremos de cada elemento, para la cabecera */
    printf("Archivo (Intro = Arch.txt): ");
    if (fgets(nombre, sizeof nombre, stdin) == NULL || sscanf(nombre, "%255s", nombre) != 1)
        sprintf(nombre, "Arch.txt");
    if ((f = fopen(nombre, "r")) == NULL)
    {
        printf("No se puede abrir %s\n", nombre);
        return 1;
    }
    /* 1.ª lectura: nodo de mayor valor y número de elementos */
    while (fgets(linea, sizeof linea, f) != NULL)
        if (LineaElemento(linea, &ini, &fin))
        {
            if (ini == fin)
            {
                printf("Elemento no permitido: %d-%d conecta un vértice consigo mismo\n", ini, fin);
                return 1;
            }
            if (ini + 1 > nodos) nodos = ini + 1;   /* los nodos empiezan en 0 */
            if (fin + 1 > nodos) nodos = fin + 1;
            elementos++;
        }
    if (elementos == 0)
    {
        puts("El archivo no tiene elementos");
        return 1;
    }
    /* creación dinámica: una fila por nodo, una columna por elemento */
    m = malloc(nodos * sizeof(int *));
    desde = malloc(elementos * sizeof(int));
    hasta = malloc(elementos * sizeof(int));
    if (m == NULL || desde == NULL || hasta == NULL)
        return 1;
    for (i = 0; i < nodos; i++)
        if ((m[i] = calloc(elementos, sizeof(int))) == NULL)   /* todo a 0 */
            return 1;
    /* 2.ª lectura: +1 en el nodo del que sale, -1 en el que llega */
    rewind(f);
    e = 0;
    while (fgets(linea, sizeof linea, f) != NULL)
        if (LineaElemento(linea, &ini, &fin))
        {
            m[ini][e] = 1;
            m[fin][e] = -1;
            desde[e] = ini;
            hasta[e] = fin;
            e++;
        }
    fclose(f);
    printf("\n   ");
    for (e = 0; e < elementos; e++)
    {
        snprintf(linea, sizeof linea, "%d(%d-%d)", e + 1, desde[e], hasta[e]);
        printf("%9s", linea);  /* cabecera: elemento (nodos que une) */
    }
    printf("\n");
    for (i = 0; i < nodos; i++)
    {
        printf("%2d ", i);
        for (e = 0; e < elementos; e++)
            printf("%9d", m[i][e]);
        printf("\n");
        free(m[i]);
    }
    free(m);
    free(desde);
    free(hasta);
    return 0;
}
