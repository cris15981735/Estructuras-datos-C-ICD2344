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
 * RECONSTRUIDA: el libro remite el código a su página web (página 435),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 *
 * Las figuras de ejemplo (mapas y tablas, páginas 433-434) se transcriben
 *   como texto ('*' = celda con microorganismo vivo, '.' = celda vacía).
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
 * [Figura (página 433) transcrita a texto:]
 *
 *     MAPA          NUEVO MAPA
 *     . * . . .     . . . . .
 *     . * . . .     . . . . .
 *     . . . . .     . . . . .
 *     . . . . *     . . . * *
 *     . . . * *     . . . * *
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
 * [Figura (página 434) transcrita a texto:]
 *
 *     MAPA          NÚMERO DE VECINOS (tabla auxiliar donde se registra
 *     . * . . .     2 1 2 0 0           el número de vecinos de cada celda)
 *     . * . . .     2 1 2 0 0
 *     . . . . .     1 1 1 1 1
 *     . . . . *     0 0 1 3 2
 *     . . . * *     0 0 1 2 2
 *
 *     LISTA DE VIVOS (los que les corresponde nacer)
 *       1            <- número de elementos de la lista
 *       | 4 4 |      <- celdas (fila y columna de cada una)
 *
 *     LISTA DE MUERTOS (los que les corresponde morir)
 *       2
 *       | 1 2 | 2 2 |
 *
 *     SIGUIENTES VIVOS                     SIGUIENTES MUERTOS
 *       0 (número de elementos de la lista)  0
 *       Lista celdas (fila y columna de      | ... | ... |
 *       cada una)
 *
 *   "Variables con estructura análoga, inicialmente vacías. Almacenarán las
 *   celdas donde deben nacer o morir microorganismos en la siguiente
 *   generación)."
 *
 *   (AÑADIDO: las celdas de las listas se numeran desde 1; la celda 4 4 es la fila 4,
 *   columna 4 del MAPA.)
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

#include <stdio.h>
#include <string.h>

#define MAXF 20                /* filas y columnas máximas de la rejilla */
#define MAXC 40
#define MAXL (MAXF * MAXC * 9) /* celdas que pueden entrar en una lista */

/* Lista de celdas (fila y columna de cada una) y su número de elementos */
typedef struct
{
    int n;
    int f[MAXL], c[MAXL];
} Lista;

int filas, columnas;
char mapa[MAXF][MAXC];         /* 1 vivo, 0 muerto */
int vecinos[MAXF][MAXC];       /* vecinos vivos de cada celda */

void Anade(Lista *l, int f, int c)
{
    if (l->n < MAXL)
    {
        l->f[l->n] = f;
        l->c[l->n] = c;
        l->n++;
    }
}

void EscribeMapa(int gen)
{
    int i, j;
    printf("Generación %d\n", gen);
    for (i = 0; i < filas; i++)
    {
        for (j = 0; j < columnas; j++)
            printf("%c", mapa[i][j] ? '*' : '.');
        printf("\n");
    }
}

/* Suma d (+1 o -1) a los vecinos de las celdas que rodean a (f,c). Las
   celdas de los bordes tienen menos de 8 vecinas. Al sumar, las que
   llegan a 3 pueden nacer y las que llegan a 4 morir; al restar, las que
   llegan a 3 pueden nacer y las que llegan a 1 morir. */
void CambiaVecinos(int f, int c, int d, Lista *sigVivos, Lista *sigMuertos)
{
    int i, j;
    for (i = f - 1; i <= f + 1; i++)
        for (j = c - 1; j <= c + 1; j++)
        {
            if (i < 0 || i >= filas || j < 0 || j >= columnas || (i == f && j == c))
                continue;
            vecinos[i][j] += d;
            if (vecinos[i][j] == 3)
                Anade(sigVivos, i, j);
            else if ((d > 0 && vecinos[i][j] == 4) || (d < 0 && vecinos[i][j] == 1))
                Anade(sigMuertos, i, j);
        }
}

int main(void)
{
    static Lista vivos, muertos, sigVivos, sigMuertos, nacen, mueren;
    char linea[MAXC + 2];
    int gen, generaciones, i, j, k, f, c;
    printf("Filas, columnas y generaciones: ");
    if (scanf("%d %d %d ", &filas, &columnas, &generaciones) != 3 ||
        filas < 1 || filas > MAXF || columnas < 1 || columnas > MAXC)
        return 1;
    printf("Mapa ('*' vivo, '.' vacío), una fila por línea:\n");
    for (i = 0; i < filas; i++)
    {
        if (fgets(linea, sizeof linea, stdin) == NULL)
            return 1;
        for (j = 0; j < columnas; j++)
            mapa[i][j] = (j < (int)strlen(linea) && linea[j] == '*');
    }
    /* número de vecinos de cada celda y listas iniciales */
    for (i = 0; i < filas; i++)
        for (j = 0; j < columnas; j++)
            if (mapa[i][j])
                CambiaVecinos(i, j, +1, &sigVivos, &sigMuertos);
    sigVivos.n = sigMuertos.n = 0;  /* las listas se calculan aquí abajo */
    for (i = 0; i < filas; i++)
        for (j = 0; j < columnas; j++)
            if (!mapa[i][j] && vecinos[i][j] == 3)
                Anade(&vivos, i, j);
            else if (mapa[i][j] && (vecinos[i][j] < 2 || vecinos[i][j] > 3))
                Anade(&muertos, i, j);
    EscribeMapa(0);
    for (gen = 1; gen <= generaciones; gen++)
    {
        /* nacimientos y muertes a la vez: se deciden con los vecinos de la
           generación anterior, que aún no se han tocado. Se comprueba de
           nuevo cada condición, porque las listas pueden tener celdas
           repetidas o que ya no la cumplen. */
        nacen.n = mueren.n = 0;
        for (k = 0; k < vivos.n; k++)
        {
            f = vivos.f[k];
            c = vivos.c[k];
            if (!mapa[f][c] && vecinos[f][c] == 3)
            {
                mapa[f][c] = 1;    /* a partir de aquí ya no se repite */
                Anade(&nacen, f, c);
            }
        }
        for (k = 0; k < muertos.n; k++)
        {
            f = muertos.f[k];
            c = muertos.c[k];
            if (mapa[f][c] && (vecinos[f][c] < 2 || vecinos[f][c] > 3))
            {
                /* una celda que acaba de nacer tiene 3 vecinos: no muere */
                mapa[f][c] = 0;
                Anade(&mueren, f, c);
            }
        }
        EscribeMapa(gen);
        /* solo cambian los vecinos alrededor de las celdas que cambiaron */
        sigVivos.n = sigMuertos.n = 0;
        for (k = 0; k < nacen.n; k++)
            CambiaVecinos(nacen.f[k], nacen.c[k], +1, &sigVivos, &sigMuertos);
        for (k = 0; k < mueren.n; k++)
            CambiaVecinos(mueren.f[k], mueren.c[k], -1, &sigVivos, &sigMuertos);
        vivos = sigVivos;
        muertos = sigMuertos;
    }
    return 0;
}
