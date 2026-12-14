/*
 * Problema 4.3 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 64-66
 *
 * Enunciado:
 *   Se trata de diseñar un programa que simule un tablero de ajedrez (n
 *   filas y n columnas) y un caballo que se mueve según las reglas de dicho
 *   juego y averigüe si es posible que el caballo efectúe un recubrimiento
 *   del tablero completo; es decir visite cada cuadro del tablero
 *   exactamente una vez.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void); funciones sin parámetros con (void).
 * OBSERVACIÓN: con N = 8 este backtracking sin heurística puede tardar mucho.
 */
#include <stdio.h>

#define N 8               /* tamaño del tablero (N x N) */
#define n (N + 1)         /* se usan índices 1..N, por eso el array mide N+1 */
#define Ncuadrado (N * N) /* número de casillas: objetivo de la búsqueda */

#define True 1
#define False 0

void Caballo(int i, int Posx, int Posy, int *exito);
void PresentaResultado(void);

/* Tab[x][y] = 0 si la casilla no se ha visitado; si no, el número de salto
   con el que se llegó. Es global para no pasarla en cada llamada. */
int Tab[n][n];

/* Los 8 saltos del caballo como desplazamientos (dx, dy). */
int Movimiento[8][2] = {{2, 1}, {1, 2}, {-1, 2}, {-2, 1},
                        {-2, -1}, {-1, -2}, {1, -2}, {2, -1}};

/* Backtracking: intenta dar el salto número i desde (Posx, Posy).
   *exito se pone a True cuando se han cubierto las N*N casillas. */
void Caballo(int i, int Posx, int Posy, int *exito)
{
    int Cx, Cy;   /* casilla destino del salto que se prueba */
    int Mov;      /* índice del salto que se prueba (0..7) */

    *exito = False;
    Mov = 0;
    while ((Mov < 8) && !(*exito))
    {
        Cx = Posx + Movimiento[Mov][0];
        Cy = Posy + Movimiento[Mov][1];
        /* aceptable si cae dentro del tablero y la casilla está libre */
        if ((Cx >= 1) && (Cx <= N) && (Cy >= 1) && (Cy <= N) && (Tab[Cx][Cy] == 0))
        {
            Tab[Cx][Cy] = i;   /* anota */
            if (i < Ncuadrado)
            {
                Caballo(i + 1, Cx, Cy, exito);
                if (!(*exito))
                    Tab[Cx][Cy] = 0;   /* no lleva a solución: borra y prueba otro */
            }
            else
                *exito = True;   /* último salto: tablero completo */
        }
        Mov++;
    }
}

/* Muestra el número de salto de cada casilla. */
void PresentaResultado(void)
{
    int i, j;
    for (i = 1; i <= N; i++)
        for (j = 1; j <= N; j++)
            printf("%d %c", Tab[i][j], (j < N ? ' ' : '\n'));
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    int solucion;   /* True si se encontró un recorrido completo */
    Tab[1][1] = 1;  /* el caballo empieza en (1,1): salto número 1 */
    Caballo(2, 1, 1, &solucion);
    if (solucion)
    {
        puts("\nEl problema tiene solucion:\n");
        PresentaResultado();
    }
    else
        puts(" No se ha encontrado solucion al problema \n ");
    return 0;
}
