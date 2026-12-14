/*
 * Problema 4.5 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 68-69
 *
 * Enunciado:
 *   Modificar el programa anterior para encontrar todas las posibles
 *   soluciones del problema de las N=8 reinas.
 *
 * El libro solo da EnsayaTodasLasReinas; el resto se toma del problema 4.4.
 * Según el libro se obtienen 92 soluciones distintas.
 */
#include <stdio.h>

/* DEPENDENCIA: declaraciones y funciones del problema 4.4. */
#define N 8
#define n (N + 1)
#define True 1
#define False 0

int Reinas[n];                                     /* Reinas[i] = columna de la reina de la fila i */
int DiagPrin[2 * N], DiagSec[2 * N], Col[n];       /* True = libre */
int NumSoluciones = 0;   /* AÑADIDO: contador para comprobar las 92 soluciones */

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

void Anota(int i, int j)
{
    Col[j] = False;
    DiagPrin[i - j + N] = False;
    DiagSec[i + j - 1] = False;
    Reinas[i] = j;
}

void BorraAnotacion(int i, int j)
{
    Col[j] = True;
    Reinas[i] = 0;
    DiagPrin[i - j + N] = True;
    DiagSec[i + j - 1] = True;
}

int Aceptable(int i, int j)
{
    return (Col[j] && DiagPrin[i - j + N] && DiagSec[i + j - 1]);
}

void EscribeSolucion(void)
{
    int i;
    NumSoluciones++;   /* AÑADIDO */
    puts("\n Número de columna se colocan cada reina\n");
    for (i = 1; i <= N; i++)
        printf("\t Reina %d       en columna %d \n", i, Reinas[i]);
}
/* FIN DEPENDENCIA */

/* Backtracking de todas las soluciones: a diferencia del 4.4 no se corta
   al encontrar una; siempre se borra la anotación y se prueba la columna
   siguiente, así se recorren todas las ramas. */
void EnsayaTodasLasReinas(int i)
{
    int j = 0;   /* columna que se prueba */
    do
    {
        j++;
        if (Aceptable(i, j))
        {
            Anota(i, j);
            if (i < N)
                EnsayaTodasLasReinas(i + 1);
            else
                EscribeSolucion();
            BorraAnotacion(i, j);
        }
    } while (j < N);
}

/* AÑADIDO: main, no está en el libro. */
int main(void)
{
    Inicializa();
    EnsayaTodasLasReinas(1);
    printf("\nTotal de soluciones: %d (el libro indica 92)\n", NumSoluciones);
    return 0;
}
