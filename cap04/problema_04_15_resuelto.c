/*
 * Problema 4.15 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 89-94
 *
 * Enunciado:
 *   Escribir un programa que usando los cuatro movimientos del laberinto,
 *   arriba, abajo, izquierda y derecha calcule: una solución, si existe; el
 *   total de las soluciones; la mejor solución en cuanto a menor número de
 *   pasos. Los datos de entrada se reciben en un fichero de texto
 *   laberinto.dat que tiene la siguiente estructura:
 *   • La primera línea tiene dos números enteros que son el número de filas
 *     nf y el número de columnas nc del laberinto. (ambos números están en
 *     el rango 2..15 y no hace falta comprobar que lo cumplen)
 *   • Las siguientes nf líneas tienen un total de nc números enteros cada
 *     una de ellas separados por blancos que pueden ser: ceros, unos, doses
 *     o treses o cuatros: cero indica muro (no se puede pisar la casilla);
 *     uno indica libre; dos indica libre con penalización de un paso; tres
 *     indica libre con penalización de dos pasos; cuatro indica libre con
 *     penalización de tres pasos. Es decir si se pasa por una de ellas se
 *     cuenta para el caso: Uno, un paso; Dos, dos pasos; Tres, tres pasos;
 *     Cuatro cuatro pasos.
 *   • La última línea del fichero tiene cuatro números enteros Fe = fila de
 *     entrada. Ce = Columna de entrada. Fs = fila de salida. Cs = columna
 *     de salida.
 *
 * Cambios de portabilidad respecto al libro:
 *   - Se quitan las llamadas a system("PAUSE") (solo Windows).
 *   - fopen con modo "rt" -> "r" ("t" no es estándar).
 *   - int main(int argc, char *argv[]) -> int main(void) (no se usaban).
 * Correcciones:
 *   - "aberinto[u][v]" -> laberinto[u][v] (errata).
 *   - Escribe y ensayar se declaraban int sin devolver nada: se declaran void.
 * OBSERVACIÓN: el enunciado nombra el archivo laberinto.dat, pero el código
 *   del libro abre "laber3.dat". Se conserva el nombre del código. En esta
 *   carpeta, laber3.dat trae el laberinto de la primera ejecución del libro.
 * Salida del libro con ese laberinto: 1335 soluciones; mejor solución de
 *   14 pasos.
 */
#include <stdio.h>
#include <stdlib.h>   /* exit */

#define maxF 16   /* filas del array: se usan índices 1..15 */
#define maxC 16   /* columnas del array */
#define maxf (maxF - 1)
#define maxc (maxC - 1)

/* (MovX[k], MovY[k]): derecha, arriba, izquierda, abajo. */
int MovX[4];
int MovY[4];
int nf, nc;          /* filas y columnas del laberinto */
int fe, ce, fs, cs;  /* fila/columna de entrada y de salida */
int c = 0;           /* número de soluciones (Ensayart) */
int mejor = maxF * maxC;   /* menor número de pasos encontrado (cota inicial) */
/* Casillas: 0 muro; 1..4 libre (con su coste); negativo = pisada (-paso). */
int laberinto[maxF][maxC], laberintoopt[maxF][maxC];

void Escribe(int laberinto[maxF][maxC], int nf, int nc)
{
    int i, j;
    for (i = 1; i <= nf; i++)
    {
        for (j = 1; j <= nc; j++)
            printf("%3d", laberinto[i][j]);
        printf("\n");
    }
}

/* Copia laberinto en aux, para repetir la búsqueda sobre el original. */
void Copia(int laberinto[maxF][maxC], int aux[maxF][maxC])
{
    int i, j;
    for (i = 1; i <= nf; i++)
        for (j = 1; j <= nc; j++)
            aux[i][j] = laberinto[i][j];
}

/* Una solución. Desde (x,y) prueba los 4 movimientos. Es aceptable si cae
   dentro y la casilla está libre (1..4). Se anota -i (número de paso,
   negativo para no confundirlo con 1..4) y se guarda el valor original en
   aux para restaurarlo si no hay éxito. */
void ensayar(int i, int x, int y, int *Exito)
{
    int k;      /* movimiento que se prueba (0..3) */
    int u, v;   /* casilla destino */
    int aux;    /* valor original de la casilla destino */
    k = -1;
    do
    {
        k++;
        u = x + MovX[k];
        v = y + MovY[k];
        if (1 <= u && u <= nf && 1 <= v && v <= nc)
            if (1 <= laberinto[u][v] && laberinto[u][v] <= 4)
            {
                aux = laberinto[u][v];   /* CORRECCIÓN: antes "aberinto" */
                laberinto[u][v] = -i;
                if ((u == fs) && (v == cs))
                    (*Exito) = 1;
                else
                    ensayar(i + 1, u, v, Exito);
                if (!(*Exito))
                    laberinto[u][v] = aux;
            }
    } while (k < 3 && !(*Exito));
}

/* Todas las soluciones: mismo esquema, pero no se detiene; cuenta en c. */
void Ensayart(int i, int x, int y)
{
    int k, u, v, aux;
    k = -1;
    do
    {
        k++;
        u = x + MovX[k];
        v = y + MovY[k];
        if (1 <= u && u <= nf && 1 <= v && v <= nc)
            if (1 <= laberinto[u][v] && laberinto[u][v] <= 4)
            {
                aux = laberinto[u][v];
                laberinto[u][v] = -i;
                if ((u == fs) && (v == cs))
                    c++;
                else
                    Ensayart(i + 1, u, v);
                laberinto[u][v] = aux;
            }
    } while (k < 3);
}

/* Mejor solución: i acumula los pasos con penalización (i + aux), y se
   anota -i-aux. Al llegar a la salida, si mejora "mejor" se guarda copia. */
void ensayarmejor(int i, int x, int y)
{
    int k, u, v, aux;
    k = -1;
    do
    {
        k++;
        u = x + MovX[k];
        v = y + MovY[k];
        if (1 <= u && u <= nf && 1 <= v && v <= nc)
            if (1 <= laberinto[u][v] && laberinto[u][v] <= 4)
            {
                aux = laberinto[u][v];
                laberinto[u][v] = -i - aux;
                if ((u != fs) || (v != cs))
                    ensayarmejor(i + aux, u, v);
                else if (i + aux < mejor)   /* solución y además mejor */
                {
                    mejor = i + aux;
                    Copia(laberinto, laberintoopt);
                }
                laberinto[u][v] = aux;
            }
    } while (k < 3);
}

/* Lee nf, nc, la matriz y fe ce fs cs desde el archivo. */
void leelaberinto(void)
{
    int i, j;
    FILE *f;   /* archivo de datos */
    f = fopen("laber3.dat", "r");   /* CAMBIO: antes modo "rt" */
    if (f == NULL)
    {
        puts(" error al abrir el archivo origen\n");
        exit(-1);   /* CAMBIO: antes además system("PAUSE") */
    }
    fscanf(f, " %d %d\n", &nf, &nc);
    printf(" Filas = %d Columnas = %d\n", nf, nc);
    for (i = 1; i <= nf; i++)
    {
        for (j = 1; j <= nc; j++)
            fscanf(f, "%d", &laberinto[i][j]);
        fscanf(f, "\n");
    }
    fscanf(f, "%d%d%d%d", &fe, &ce, &fs, &cs);
    printf(" fe = %d ce = %d fs = %d cs = %d\n", fe, ce, fs, cs);
    fclose(f);
}

int main(void)
{
    int Exito;                     /* 1 si ensayar encontró camino */
    int laberinto1[maxF][maxC];    /* copia del laberinto original */

    leelaberinto();
    Escribe(laberinto, nf, nc);
    Copia(laberinto, laberinto1);
    MovX[0] = 0;  MovY[0] = 1;  MovX[1] = -1; MovY[1] = 0;
    MovX[2] = 0;  MovY[2] = -1; MovX[3] = 1;  MovY[3] = 0;
    if (laberinto[fe][ce] == 0)
        printf(" no se puede entrar\n");   /* CAMBIO: sin system("PAUSE") */
    else
    {
        laberinto[fe][ce] = -1;   /* la entrada es el paso 1 */
        Exito = 0;
        ensayar(2, fe, ce, &Exito);
        if (Exito)
        {
            printf("Encontrada solucion \n");
            Escribe(laberinto, nf, nc);
        }
        else
            printf(" no solucion\n");
        if (Exito)
        {
            Copia(laberinto1, laberinto);
            Ensayart(2, fe, ce);
            printf("numero total de soluciones = %d\n", c);
            Copia(laberinto1, laberinto);
            printf(" laberinto optimo\n");
            Escribe(laberinto, nf, nc);
            /* la entrada cuenta su propio coste: se marca en negativo */
            laberinto[fe][ce] = -laberinto[fe][ce];
            ensayarmejor(-laberinto[fe][ce], fe, ce);
            printf(" mejor solucion encontrada \n");
            Escribe(laberintoopt, nf, nc);
            printf(" numero de pasos dados = %d\n", mejor);
        }
    }
    return 0;
}
