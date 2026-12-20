/*
 * Problema 17.24 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 429-430
 *
 * Enunciado (enunciado reescrito):
 *   En la figura siguiente se representa una porción de la red del metro de
 *   una ciudad imaginaria. Sabiendo que entre dos estaciones de la misma
 *   línea, el tiempo que se tarda, es de 5 minutos y que el tiempo de
 *   transbordo de una línea a otra es de 8 minutos, se pide:
 *   - Modelizar mediante un grafo dicha porción de plano. Realizar las
 *     declaraciones necesarias para representarlo en memoria.
 *   - Escribir un programa que calcule el tiempo mínimo entre cada par de
 *     estaciones de metro así como los recorridos correspondientes a dichos
 *     tiempo.
 *   [Figura de la página 429 transcrita a texto: estaciones y tramos.]
 *     Línea a: a1 - a2 - a3 - a4 - a5 - a6 - a7
 *     Línea b: b1 - b2 - b3 - b4
 *     Línea c: c1 - c2 - c3 - c4
 *     Línea d: d1 - d2 - d3 - c2
 *     Estaciones de transbordo (un solo círculo en el plano):
 *       a3 = b1 = c1,   c2 (líneas c y d),   d1 = a7.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 429),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 *
 * OBSERVACIÓN: en la figura de la modelización no hay arco entre b1 y c1,
 *   así que pasar de la línea b a la c cuesta dos transbordos (16 minutos,
 *   a través de a3). Se respeta la figura.
 *
 * Las dos figuras del plano (página 429) se transcriben como listas de
 *   tramos.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * El problema que se presentea para modalizar el grafo es el de representación
 * de los transbordos entre líneas. Esto se resuelve representando cada estación
 * de transbordo en otras dos, con un arco que las una que será el tiempo de
 * transbordo (8 minutos), de la siguiente forma:
 *
 * [Figura (página 429) transcrita a texto: el mismo plano con las
 *  estaciones de transbordo desdobladas. El nodo de la línea d que está junto
 *  a c2 se llama d4. Los arcos dentro de cada recuadro son de transbordo.]
 *   Tramos (5 minutos):
 *     a1-a2, a2-a3, a3-a4, a4-a5, a5-a6, a6-a7,
 *     b1-b2, b2-b3, b3-b4,
 *     c1-c2, c2-c3, c3-c4,
 *     d1-d2, d2-d3, d3-d4
 *   Transbordos (8 minutos):
 *     recuadro {a3, c1, b1}: a3-c1, a3-b1
 *     recuadro {c2, d4}:     c2-d4
 *     recuadro {d1, a7}:     d1-a7
 *
 * - Para la codificación del algoritmo se usan las variables globales D[n][n]
 *   para la decodificación de los caminos Q[n][n], A[n][n] y almacenar la
 *   matriz de Floyd y los pesos de los arcos. La matriz V[n][n] almacena los
 *   nombres de las estaciones. Las funciones Floyd DecodificaCamino, y
 *   DecodificaCaminoRecursivamente, son el algoritmo de Floyd y la
 *   decodificación de los caminos tal y como se explica en teoría. La función
 *   Inicializa se encarga de inicializar la matriz D y las matrices A y V según
 *   el enunciado. La función EscribeTodoCaminos, se encarga de escribirlos.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

#include <stdio.h>

#define n 19                   /* estaciones (las de transbordo, desdobladas) */
#define Infinito 10000
#define TRAMO 5                /* minutos entre dos estaciones de una línea */
#define TRANSBORDO 8           /* minutos para cambiar de línea */

char V[n][3];                  /* nombre de cada estación */
int A[n][n];                   /* peso de los arcos (Infinito si no hay) */
int Q[n][n];                   /* matriz de Floyd: tiempos mínimos */
int D[n][n];                   /* estación intermedia del camino (-1: directo) */

/* Busca el índice de una estación por su nombre */
int Indice(const char *s)
{
    int i;
    for (i = 0; i < n; i++)
        if (V[i][0] == s[0] && V[i][1] == s[1])
            return i;
    return -1;
}

void Arco(const char *x, const char *y, int peso)   /* arco no dirigido */
{
    int i = Indice(x), j = Indice(y);
    A[i][j] = A[j][i] = peso;
}

/* Carga el plano de la figura (página 429): nombres, tramos y transbordos */
void Inicializa(void)
{
    static const char *nombres[n] = {"a1", "a2", "a3", "a4", "a5", "a6", "a7",
                                     "b1", "b2", "b3", "b4", "c1", "c2", "c3",
                                     "c4", "d1", "d2", "d3", "d4"};
    int i, j;
    for (i = 0; i < n; i++)
    {
        V[i][0] = nombres[i][0];
        V[i][1] = nombres[i][1];
        V[i][2] = '\0';
        for (j = 0; j < n; j++)
            A[i][j] = (i == j) ? 0 : Infinito;
    }
    Arco("a1", "a2", TRAMO); Arco("a2", "a3", TRAMO); Arco("a3", "a4", TRAMO);
    Arco("a4", "a5", TRAMO); Arco("a5", "a6", TRAMO); Arco("a6", "a7", TRAMO);
    Arco("b1", "b2", TRAMO); Arco("b2", "b3", TRAMO); Arco("b3", "b4", TRAMO);
    Arco("c1", "c2", TRAMO); Arco("c2", "c3", TRAMO); Arco("c3", "c4", TRAMO);
    Arco("d1", "d2", TRAMO); Arco("d2", "d3", TRAMO); Arco("d3", "d4", TRAMO);
    Arco("a3", "c1", TRANSBORDO); Arco("a3", "b1", TRANSBORDO);
    Arco("c2", "d4", TRANSBORDO); Arco("d1", "a7", TRANSBORDO);
}

/* Floyd: para cada k, se mira si pasar por k acorta el camino de i a j y,
   si es así, se anota k en D[i][j] para poder reconstruir el recorrido. */
void Floyd(void)
{
    int i, j, k;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
        {
            Q[i][j] = A[i][j];
            D[i][j] = -1;
        }
    for (k = 0; k < n; k++)
        for (i = 0; i < n; i++)
            for (j = 0; j < n; j++)
                if (Q[i][k] + Q[k][j] < Q[i][j])
                {
                    Q[i][j] = Q[i][k] + Q[k][j];
                    D[i][j] = k;
                }
}

/* Escribe las estaciones intermedias de i a j (sin i ni j): el camino de
   i a j pasa por k = D[i][j], así que es el de i a k más el de k a j. */
void DecodificaCaminoRecursivamente(int i, int j)
{
    int k = D[i][j];
    if (k != -1)
    {
        DecodificaCaminoRecursivamente(i, k);
        printf(" %s", V[k]);
        DecodificaCaminoRecursivamente(k, j);
    }
}

void DecodificaCamino(int i, int j)
{
    printf("%s", V[i]);
    DecodificaCaminoRecursivamente(i, j);
    printf(" %s", V[j]);
}

/* Cada estación de transbordo está desdoblada: entre sus copias (a3, b1,
   c1; c2, d4; d1, a7) solo hay transbordo, así que se escriben todos los
   pares, también esos. */
void EscribeTodoCaminos(void)
{
    int i, j;
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
        {
            printf("%s-%s %3d min: ", V[i], V[j], Q[i][j]);
            DecodificaCamino(i, j);
            printf("\n");
        }
}

int main(void)
{
    Inicializa();
    Floyd();
    EscribeTodoCaminos();
    return 0;
}
