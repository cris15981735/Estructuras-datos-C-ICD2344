/*
 * Problema 4.10 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 79-82
 *
 * Enunciado:
 *   Se dispone de un tablero de ajedrez de orden NxN (8x8). Se dice que una
 *   casilla del tablero está cubierta si sobre dicha casilla está
 *   posicionado un caballo, o si existe un caballo en otra posición que con
 *   un movimiento pueda desplazarse hasta dicha casilla. Obsérvese que con
 *   un único caballo es posible cubrir un máximo de 9 casillas y un mínimo
 *   de 1. Se pide escribir un programa que determine el menor número de
 *   caballos que son necesarios para cubrir todas las casillas de un tablero
 *   de orden N x N.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void).
 * Correcciones:
 *   - En main, "for (i = 1; i < n; i++);" tenía un ';' sobrante: el bucle
 *     interior se ejecutaba una sola vez con i == n, fuera del rango usado
 *     (y fuera del array si n = 8). Se quita el ';'.
 *   - El "if ... else ; else" anidado se escribe con llaves (misma lógica),
 *     para evitar el else vacío y la ambigüedad del else colgante.
 * Diferencia con la salida del libro: el código imprime "caboptimo4" (sin
 *   espacio) y el libro muestra "caboptimo 4". Los valores coinciden.
 */
#include <stdio.h>

#define N 8          /* tamaño máximo del tablero */
#define N1 (N + 1)   /* índices 1..N */

/* (a[k], b[k]), k = 1..8: los 8 saltos del caballo (como en el 4.3). */
int a[9], b[9];
/* Pisado[i][j] < 0: la casilla está cubierta (-k = cubierta k veces). */
int Pisado[N1][N1], PisadoOptimo[N1][N1];
/* Caballo[i][j] = número del caballo puesto en (i,j), 0 si no hay. */
int Caballo[N1][N1], CaballoOptimo[N1][N1];
int ContDeSoluciones;   /* veces que se mejoró el óptimo */
int NumeroPisados;      /* casillas cubiertas en la solución en curso */
int Cabopt;             /* menor número de caballos encontrado */
int n;                  /* lado elegido + 1 (para usar i < n con índices 1..lado) */
int Ncuadrado;          /* casillas del tablero: objetivo de NumeroPisados */

/* Muestra la solución en curso (el libro deja la llamada comentada). */
void Solucion(void)
{
    int i, j;
    for (i = 1; i < n; i++)
    {
        for (j = 1; j < n; j++)
            printf("%5d", Pisado[i][j]);
        printf(" valor de p = %d \n", NumeroPisados);
    }
    printf(" solución %d,\n", ContDeSoluciones);
}

/* Copia la primera matriz en la segunda. */
void CopiaArray(int PisadoOptimo[N1][N1], int Pisado2[N1][N1])
{
    int i, j;
    for (i = 1; i < n; i++)
        for (j = 1; j < n; j++)
            Pisado2[i][j] = PisadoOptimo[i][j];
}

/* Coloca el caballo número cab en cada casilla libre y explora.
   Anotar: marca la casilla y las 8 que cubre (Pisado--); si una pasa de 0
   a -1 es nueva cubierta y suma a NumeroPisados. Borrar hace lo inverso.
   Poda: solo sigue si con un caballo más aún se puede mejorar Cabopt. */
void ensayarn(int cab)
{
    int i, j;   /* casilla donde se pone el caballo */
    int k;      /* salto que se revisa (1..8) */
    int u, v;   /* casilla cubierta por el salto k */

    for (i = 1; i < n; i++)
        for (j = 1; j < n; j++)
            if (Caballo[i][j] == 0)   /* aceptable: no tiene caballo */
            {
                /* anotar */
                Pisado[i][j]--;
                if (Pisado[i][j] == -1)
                    NumeroPisados++;
                Caballo[i][j] = cab;
                for (k = 1; k <= 8; k++)
                {
                    u = i + a[k];
                    v = j + b[k];
                    if ((u < n) && (v < n) && (u > 0) && (v > 0))
                    {
                        Pisado[u][v]--;
                        if (Pisado[u][v] == -1)   /* nueva casilla cubierta */
                            NumeroPisados++;
                    }
                }
                if (NumeroPisados < Ncuadrado)
                {
                    if (cab < Cabopt)   /* aún se puede mejorar */
                        ensayarn(cab + 1);
                }
                else if (cab < Cabopt)   /* tablero cubierto: ¿es mejor? */
                {
                    /* Solucion(); */
                    Cabopt = cab;
                    CopiaArray(Pisado, PisadoOptimo);
                    CopiaArray(Caballo, CaballoOptimo);
                    ContDeSoluciones++;
                }
                /* siempre hay que borrar la anotación */
                if (Pisado[i][j] == -1)
                    NumeroPisados--;
                Pisado[i][j]++;
                Caballo[i][j] = 0;
                for (k = 1; k <= 8; k++)
                {
                    u = i + a[k];
                    v = j + b[k];
                    if ((u < n) && (v < n) && (u > 0) && (v > 0))
                    {
                        if (Pisado[u][v] == -1)
                            NumeroPisados--;
                        Pisado[u][v]++;
                    }
                }
            }
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    int i, j;
    printf("valor de n pequeño 3,4,5 mayor es muy lento ");
    scanf("%d", &n);
    Ncuadrado = n * n;
    n++;   /* a partir de aquí los índices válidos son 1..n-1 */
    a[1] = 2;  b[1] = 1;  a[2] = 1;  b[2] = 2;  a[3] = -1; b[3] = 2;
    a[4] = -2; b[4] = 1;  a[5] = -2; b[5] = -1; a[6] = -1; b[6] = -2;
    a[7] = 1;  b[7] = -2; a[8] = 2;  b[8] = -1;
    ContDeSoluciones = 0;
    NumeroPisados = 0;
    for (i = 1; i < n; i++)   /* CORRECCIÓN: sin ';' al final */
        for (j = 1; j < n; j++)
        {
            Pisado[i][j] = 0;
            Caballo[i][j] = 0;
        }
    Cabopt = Ncuadrado + 1;   /* peor caso + 1: cualquier solución lo mejora */
    NumeroPisados = 0;
    ensayarn(1);
    printf("caboptimo%d \n", Cabopt);
    for (i = 1; i < n; i++)
    {
        for (j = 1; j < n; j++)
            printf("%5d", PisadoOptimo[i][j]);
        printf("\n");
    }
    printf("caballos\n");
    for (i = 1; i < n; i++)
    {
        for (j = 1; j < n; j++)
            printf("%5d", CaballoOptimo[i][j]);
        printf("\n");
    }
    return 0;
}
