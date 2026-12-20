/*
 * Ejercicio de examen 1.3 (resuelto) - "Ejercicios de examen" (final del libro)
 * Páginas 435-436
 *
 * Enunciado:
 *   Suponga que dispone de una colección de productos químicos y una serie
 *   de cajas con capacidad suficiente para almacenarlos; no obstante,
 *   algunos de estos productos, pueden originar violentas reacciones cuando
 *   se guardan juntos, por lo que los denominaremos incompatibles. Diseñar
 *   un algoritmo que permita mediante "bactracking" determinar el mínimo
 *   número de cajas necesarias para almacenar los mencionados productos
 *   teniendo en cuenta que sólo se almacenarán en la misma caja los que sean
 *   compatibles.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 436),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: como mejora sobre el análisis, solo se prueban las cajas ya
 *   usadas y una nueva, y se poda cuando no se puede mejorar la óptima.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Para resolver el problema se supone que el máximo número de productos y de cajas es 10.
 *
 * • Las incompatibilidades entre unos productos y otros se representarán mediante una matriz, donde filas y columnas repre-
 *   sentan los productos de tal manera que si un producto i es incompatible con otro j, la celda correspondiente de la matriz
 *   almacenará verdad y cuando sean compatibles almacenará falso
 * • La solución será almacenada en un registro con dos campos, uno de tipo array con tantos elementos como productos donde se
 *   guardará la caja correspondiente a cada producto, y otro de tipo entero donde se almacenará el número máximo de cajas.
 * • El problema se divide en pasos, donde se considera cada uno de los productos y en cada paso se analizan las distintas posibili-
 *   dades. Las posibilidades para un determinado producto i son las distintas cajas. La función aceptable, se encarga de decidir
 *   si es posible guardar el producto i en una determinada caja. Será factible si la caja es distinta de la que tengan todos productos
 *   incompatibles con él, en cuyo caso se anota, es decir se asigna al producto su caja (borrar anotación, es marcarlo como sin caja).
 *   La función Distinta, se encarga de decidir si la caja en la que se va a almacenar un producto es una nueva caja, es decir una
 *   caja donde aun no se ha almacenado nada, por tanto el número de cajas necesarias para almacenar los productos se incremen-
 *   tará en una unidad. Para encontrar la solución óptima hay que hallar todas las soluciones, es decir todas formas de almacena-
 *   miento posibles sin que ocurran reacciones peligrosas, y quedarse con aquella que requiera un menor número de cajas.
 * • Otras funciones interesantes son, la función inicializar, encargada de almacenar la información sobre productos incom-
 *   patibles, así como inicializar una solución cuyo número de cajas sea infinito y la función EscribeSolución, que escribe
 *   la solución óptima.
 *
 * Codificación (Ver página web del libro)
 */

#include <stdio.h>

#define MAX 10                 /* productos y cajas como máximo */
#define Infinito 1000

typedef struct
{
    int caja[MAX];             /* caja de cada producto (-1: sin caja) */
    int ncajas;                /* cajas usadas */
} Solucion;

int n;                         /* número de productos */
int incompatible[MAX][MAX];    /* 1 si los productos i y j reaccionan */
Solucion actual, optima;

/* Lee las incompatibilidades y deja una solución óptima con infinitas
   cajas, para que la primera solución encontrada la mejore. */
int inicializar(void)
{
    int k, m, i, j;            /* m: número de parejas incompatibles */
    printf("Número de productos (1-%d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 0;
    printf("Número de parejas incompatibles y cada pareja (i j, desde 0): ");
    if (scanf("%d", &m) != 1)
        return 0;
    for (k = 0; k < m; k++)
    {
        if (scanf("%d %d", &i, &j) != 2 || i < 0 || i >= n || j < 0 || j >= n)
            return 0;
        incompatible[i][j] = incompatible[j][i] = 1;
    }
    for (i = 0; i < n; i++)
        actual.caja[i] = -1;
    actual.ncajas = 0;
    optima.ncajas = Infinito;
    return 1;
}

/* El producto i puede ir en la caja c si ningún producto incompatible
   con él está ya en c */
int aceptable(int i, int c)
{
    int j;
    for (j = 0; j < n; j++)
        if (incompatible[i][j] && actual.caja[j] == c)
            return 0;
    return 1;
}

/* Indica si c es una caja nueva (aún no tiene ningún producto) */
int Distinta(int c)
{
    int j;
    for (j = 0; j < n; j++)
        if (actual.caja[j] == c)
            return 0;
    return 1;
}

/* Paso i: se prueba a guardar el producto i en cada caja. Se exploran
   todas las soluciones y se guarda la de menos cajas. */
void ensayar(int i)
{
    int c, nueva;
    if (i == n)                /* todos guardados: es una solución */
    {
        if (actual.ncajas < optima.ncajas)
            optima = actual;
        return;
    }
    /* basta probar las cajas usadas y una nueva: abrir la caja 5 o la 6
       da soluciones iguales salvo el número de las cajas */
    for (c = 0; c <= actual.ncajas && c < MAX; c++)
    {
        /* poda: si ya no puede mejorar a la óptima, no sigue */
        if (Distinta(c) && actual.ncajas + 1 >= optima.ncajas)
            continue;
        if (aceptable(i, c))
        {
            nueva = Distinta(c);
            actual.caja[i] = c;            /* anotar */
            actual.ncajas += nueva;
            ensayar(i + 1);
            actual.ncajas -= nueva;        /* borrar anotación */
            actual.caja[i] = -1;
        }
    }
}

void EscribeSolucion(void)
{
    int i, c;
    printf("Mínimo número de cajas: %d\n", optima.ncajas);
    for (c = 0; c < optima.ncajas; c++)
    {
        printf("  caja %d:", c + 1);
        for (i = 0; i < n; i++)
            if (optima.caja[i] == c)
                printf(" %d", i);
        printf("\n");
    }
}

int main(void)
{
    if (!inicializar())
    {
        puts("Datos no válidos");
        return 1;
    }
    ensayar(0);
    EscribeSolucion();
    return 0;
}
