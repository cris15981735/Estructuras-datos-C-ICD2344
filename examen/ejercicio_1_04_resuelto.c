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
 *   [Gráfico de la página 436 transcrito a texto: una cruz de 5 casillas;
 *   '#' = casilla protegida.]
 *
 *         #
 *       # (1) #      (1) Posición donde se encuentra situado el soldado.
 *         #
 *
 *   Es decir, cada soldado protege su casilla y las cuatro vecinas
 *   (arriba, abajo, izquierda y derecha).
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 436),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: para no probar la misma solución en distinto orden, cada
 *   soldado se coloca en una casilla posterior a la del anterior.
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

#include <stdio.h>

#define n 4                    /* el país es una matriz n x n */
#define ncua (n * n)           /* casillas que hay que proteger */

/* Arrays paralelos a, b: desplazamientos (fila, columna) de las casillas
   que protege un soldado: la suya y las cuatro vecinas (la cruz). */
int a[5] = {0, -1, 1, 0, 0};
int b[5] = {0, 0, 0, -1, 1};

int h[n][n];                   /* veces que está protegida cada casilla */
int h1[n][n];                  /* h de la solución óptima */
int s[n][n];                   /* soldado de cada casilla (0: ninguno) */
int s1[n][n];                  /* s de la solución óptima */
int p;                         /* casillas protegidas en la solución en curso */
int soldopt;                   /* soldados de la óptima hasta el momento */

/* Suma d (+1 al anotar, -1 al borrar) a las casillas que protege un
   soldado en (f,c). p cuenta las casillas protegidas al menos una vez. */
void proteger(int f, int c, int d)
{
    int k, i, j;
    for (k = 0; k < 5; k++)
    {
        i = f + a[k];
        j = c + b[k];
        if (i < 0 || i >= n || j < 0 || j >= n)
            continue;          /* fuera del tablero */
        if (d > 0 && h[i][j]++ == 0)
            p++;               /* pasa a estar protegida */
        else if (d < 0 && --h[i][j] == 0)
            p--;
    }
}

/* Coloca el soldado número sold. Las posibilidades son las casillas sin
   soldado; para no repetir la misma solución en otro orden, cada soldado
   va en una casilla posterior a la del anterior (desde). */
void ensayarn(int sold, int desde)
{
    int k, f, c, i, j;
    for (k = desde; k < ncua; k++)
    {
        f = k / n;
        c = k % n;
        if (s[f][c] != 0)
            continue;
        s[f][c] = sold;        /* anotar */
        proteger(f, c, +1);
        if (p == ncua)         /* todo protegido: es una solución */
        {
            if (sold < soldopt)
            {
                soldopt = sold;
                for (i = 0; i < n; i++)
                    for (j = 0; j < n; j++)
                    {
                        s1[i][j] = s[i][j];
                        h1[i][j] = h[i][j];
                    }
            }
        }
        else if (sold + 1 < soldopt)   /* solo si aún puede mejorar */
            ensayarn(sold + 1, k + 1);
        proteger(f, c, -1);    /* borrar anotación */
        s[f][c] = 0;
    }
}

void solucion(void)
{
    int i, j;
    printf("Mínimo número de soldados: %d\n", soldopt);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf(" %c", s1[i][j] ? '0' + s1[i][j] : '.');
        printf("      ");
        for (j = 0; j < n; j++)
            printf(" %d", h1[i][j]);
        printf("\n");
    }
    printf("(izquierda: soldado de cada casilla; derecha: veces que está protegida)\n");
}

int main(void)
{
    p = 0;
    soldopt = ncua;            /* solución inmediata: uno por casilla */
    ensayarn(1, 0);
    solucion();
    return 0;
}
