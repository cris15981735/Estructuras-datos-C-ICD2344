/*
 * Problema 17.18 (resuelto) - Capítulo 17, "Problemas básicos"
 * Página 418
 *
 * Enunciado:
 *   Codificar el algoritmo de Ford-Fulkerson.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 418),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Los pasos del algoritmo de aumento de flujo son:
 *
 * 1. Parte de un flujo inicial, Fij= 0.
 * 2. Marcar el vértice origen s.
 * 3. Repetir hasta que sea marcado el vértice sumidero t, o bien no sea posible marcar más vertices.
 *   3.1. Si un vértice i está marcado, existe el arco (i,j) y es tal que (i,j) es arco incrementable marcar vértice j.
 *   3.2. Si un vérice i está marcado, existe el arco (j,i) y es tal que (j,i) es un arco reducible marcar el vértice j.
 * 4. Si ha sido marcado el vértice sumidero t, se tiene una cadena de aumento de flujo. Aumentar el flujo al máximo aumen-
 *    tando el flujo permitido por la cadena. Actualizar los flujos de cada arco con las unidades de aumento o disminución.
 *    Borrar todas las marcas. Volver al paso 2.
 * 5. Si no ha sido marcado el vértice t finalizar la aplicación del algoritmo, no es posible enviar más flujo desde s hata t.
 *
 * Se consideran S y T los vértices fuente y sumidero respectivamente. Cap es una Array que contiene la capacidad máxima que
 * admite cada uno de los arcos del grafo. F es un array que contendrá al final del programa el flujo total que circula a través
 * de los distintos arcos de la red. FjoTotal es el flujo total que circulará por la red del vértice fuente S al sumidero T. La codi-
 * ficación se estructura de la siguiente forma:
 *
 * • La función Imprime se encarga de escribir el flujo total de la red.
 * • La función Cadena, escribe una cadena de aumento de flujo del vértice S al vértice T. Para ello usa un array de predece-
 *   sores.
 * • La función alguno, encuentra un vértice que se encuentre en el array Finvia.
 * • La función Maxflujo codifica el algoritmo de Ford-Fulkerson. Precede es un array que indica a cada vértice el prede-
 *   cesor en una posible cadena de aumento de flujo. Mejora indica en cuanto puede mejorarse una cadena de aumento de
 *   flujo del vértice S . Finvia indica si un vértice es fin de una posible cadena incrementable de aumento de flujo. Adelante
 *   indica si el arco involucrado en la cadena, es de aumento o de disminución de lujo. Encadena indica si un vértice ya ha
 *   sido usado en alguna cadena de aumento de flujo.
 * • La función main lee las capacidades de los arcos de la red y llama a la función Maxflujo.
 *
 * Codificación (Se encuentra en la página Web del libro).
 */

#include <stdio.h>

#define MAXV 20                /* vértices como máximo */
#define False 0
#define True 1

int n;                         /* número de vértices (0..n-1) */
int Cap[MAXV][MAXV];           /* capacidad máxima de cada arco */
int F[MAXV][MAXV];             /* flujo que circula por cada arco */

void Imprime(int FjoTotal)
{
    int i, j;
    printf("Flujo total: %d\n", FjoTotal);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (Cap[i][j] > 0)
                printf("  arco %d->%d: %d de %d\n", i, j, F[i][j], Cap[i][j]);
}

/* Escribe la cadena de aumento de S a T siguiendo los predecesores desde
   T hacia atrás (recursiva para que salga en orden S ... T). Adelante
   dice si el arco que llega a v se recorre a favor (+) o en contra (-). */
void Cadena(int S, int v, const int Precede[], const int Adelante[])
{
    if (v != S)
    {
        Cadena(S, Precede[v], Precede, Adelante);
        printf(" %c%d", Adelante[v] ? '+' : '-', v);
    }
    else
        printf("  cadena: %d", S);
}

/* Devuelve un vértice que sea fin de una cadena aún por explorar
   (Finvia[v] verdadero) o -1 si no queda ninguno. */
int alguno(const int Finvia[])
{
    int v;
    for (v = 0; v < n; v++)
        if (Finvia[v])
            return v;
    return -1;
}

/* Ford-Fulkerson con marcado de vértices. Mejora[v] es lo que puede
   aumentar el flujo la cadena que llega a v; Encadena[v] indica que v ya
   está marcado. */
int Maxflujo(int S, int T)
{
    int Precede[MAXV], Mejora[MAXV], Finvia[MAXV], Adelante[MAXV], Encadena[MAXV];
    int FjoTotal = 0, i, j, v, a;
    for (i = 0; i < n; i++)    /* 1. flujo inicial 0 */
        for (j = 0; j < n; j++)
            F[i][j] = 0;
    for (;;)
    {
        for (v = 0; v < n; v++)    /* se borran las marcas */
            Finvia[v] = Encadena[v] = False;
        /* 2. se marca el origen: puede "mejorar" sin límite */
        Encadena[S] = Finvia[S] = True;
        Mejora[S] = 1 << 30;
        /* 3. se marca hasta llegar a T o no poder marcar más */
        while (!Encadena[T] && (i = alguno(Finvia)) != -1)
        {
            Finvia[i] = False;
            for (j = 0; j < n; j++)
            {
                if (Encadena[j])
                    continue;
                if (Cap[i][j] - F[i][j] > 0)   /* 3.1 arco (i,j) incrementable */
                {
                    a = Cap[i][j] - F[i][j];
                    Adelante[j] = True;
                }
                else if (F[j][i] > 0)          /* 3.2 arco (j,i) reducible */
                {
                    a = F[j][i];
                    Adelante[j] = False;
                }
                else
                    continue;
                Mejora[j] = Mejora[i] < a ? Mejora[i] : a;
                Precede[j] = i;
                Encadena[j] = Finvia[j] = True;
            }
        }
        if (!Encadena[T])      /* 5. no hay cadena: flujo máximo */
            return FjoTotal;
        /* 4. se aumenta el flujo en lo que permite la cadena */
        a = Mejora[T];
        Cadena(S, T, Precede, Adelante);
        printf("  (aumenta %d)\n", a);
        for (v = T; v != S; v = Precede[v])
            if (Adelante[v])
                F[Precede[v]][v] += a;
            else
                F[v][Precede[v]] -= a;
        FjoTotal += a;
    }
}

int main(void)
{
    int m, k, i, j, c, S, T;   /* m: número de arcos; S fuente, T sumidero */
    printf("Vértices y arcos: ");
    if (scanf("%d %d", &n, &m) != 2 || n < 2 || n > MAXV)
        return 1;
    printf("Cada arco: origen destino capacidad\n");
    for (k = 0; k < m; k++)
    {
        if (scanf("%d %d %d", &i, &j, &c) != 3 || i < 0 || i >= n || j < 0 || j >= n)
            return 1;
        Cap[i][j] = c;
    }
    printf("Fuente y sumidero: ");
    if (scanf("%d %d", &S, &T) != 2)
        return 1;
    printf("\n");
    Imprime(Maxflujo(S, T));
    return 0;
}
