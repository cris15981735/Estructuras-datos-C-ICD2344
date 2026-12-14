/*
 * Problema 4.4 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 66-68
 *
 * Enunciado:
 *   Escribir un programa que encuentre una solución del problema de colocar
 *   N = 8 reinas en un tablero de ajedrez sin que se ataquen de auerdo con
 *   las reglas del ajedrez.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void); funciones sin parámetros con (void).
 */
#include <stdio.h>

#define N 8          /* número de reinas y lado del tablero */
#define n (N + 1)    /* se usan índices 1..N, por eso los arrays miden N+1 */
#define True 1
#define False 0

void EnsayaReina(int i, int *solucion);
void EscribeSolucion(void);
void Inicializa(void);
void Anota(int i, int j);
void BorraAnotacion(int i, int j);

/* Reinas[i] = j: la reina de la fila i está en la columna j (0 = sin colocar). */
int Reinas[n];
/* True = libre. Diagonal principal de (i,j): i-j+N (1..2N-1);
   diagonal secundaria: i+j-1 (1..2N-1); columna: j. Con estos tres arrays
   se sabe en O(1) si una casilla está atacada. */
int DiagPrin[2 * N], DiagSec[2 * N], Col[n];

/* Tablero vacío: todas las columnas y diagonales libres. */
void Inicializa(void)
{
    int i;
    for (i = 1; i < n; i++)
    {
        Col[i] = True;
        Reinas[i] = 0;
    }
    for (i = 1; i < 2 * N; i++)
    {
        DiagSec[i] = True;
        DiagPrin[i] = True;
    }
}

/* Coloca la reina en (i,j) y marca como ocupadas su columna y diagonales. */
void Anota(int i, int j)
{
    Col[j] = False;
    DiagPrin[i - j + N] = False;
    DiagSec[i + j - 1] = False;
    Reinas[i] = j;
}

/* Deshace Anota (vuelta atrás). */
void BorraAnotacion(int i, int j)
{
    Col[j] = True;
    Reinas[i] = 0;
    DiagPrin[i - j + N] = True;
    DiagSec[i + j - 1] = True;
}

/* (i,j) es aceptable si ni su columna ni sus diagonales están ocupadas.
   La fila no se revisa: se coloca una reina por fila. */
int Aceptable(int i, int j)
{
    return (Col[j] && DiagPrin[i - j + N] && DiagSec[i + j - 1]);
}

/* Backtracking: coloca la reina de la fila i probando las columnas 1..N. */
void EnsayaReina(int i, int *solucion)
{
    int j = 0;   /* columna que se prueba */
    do
    {
        j++;
        if (Aceptable(i, j))
        {
            Anota(i, j);
            if (i < N)
                EnsayaReina(i + 1, solucion);
            else
                *solucion = True;   /* todas las reinas colocadas */
            if (!(*solucion))
                BorraAnotacion(i, j);   /* por aquí no hay solución */
        }
    } while (!(*solucion) && (j < N));
}

void EscribeSolucion(void)
{
    int i;
    puts("\n Número de columna se colocan cada reina\n");
    for (i = 1; i <= N; i++)
        printf("\t Reina %d       en columna %d \n", i, Reinas[i]);
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    int TieneSolucion;   /* True cuando EnsayaReina completa el tablero */
    TieneSolucion = False;
    Inicializa();
    EnsayaReina(1, &TieneSolucion);
    if (TieneSolucion)
        EscribeSolucion();
    return 0;
}
