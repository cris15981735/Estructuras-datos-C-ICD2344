/*
 * Problema 4.6 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 69-71
 *
 * Enunciado:
 *   Se trata de colocar ocho torres en un tablero de ajedrez, sin que se
 *   ataquen. Se sabe que las torres se atacan por filas y columnas. Escribir
 *   un programa recursivo que:
 *   a) Cuente el número total de soluciones del problema.
 *   b) Encuentre una solución que minimice la siguiente función:
 *      si las ocho torres se encuentran en las posiciones:
 *      (1, j1) (2, j2) (3, j3) (4, j4) (5, j5) (6, j6) (7, j7) (8, j8)
 *        SUMA(i=1..8) abs(abs(i - ji) + abs(i + ji))
 *   c) Cuente el número de soluciones que minimizan la función expresada en b.
 *   d) Presente una solución óptima.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main(void) -> int main(void); funciones sin parámetros con (void).
 *   - fabs con argumentos enteros -> abs (mismo resultado, sin advertencia).
 * OBSERVACIÓN: el código del libro no resuelve el apartado c) (no cuenta las
 *   soluciones óptimas). Se conserva tal cual.
 * Diferencia con la salida del libro: el libro muestra la cabecera
 *   "Número de columna se colocan cada torre", pero el código imprime
 *   " Solución". El resto coincide.
 */
#include <stdio.h>
#include <stdlib.h>   /* abs */

#define N 8
#define n (N + 1)   /* índices 1..N */
#define True 1
#define False 0

void EscribeSolucion(void);
void Inicializa(void);

int Torres[n];   /* Torres[i] = columna de la torre de la fila i */
int Optimo[n];   /* mejor colocación encontrada */
int Col[n];      /* Col[j] = True si la columna j está libre */
float Cont = 0;  /* número de soluciones (float en el libro; se imprime con %.0f) */
float DistanciaActual, DistanciaOptima;   /* valor de la función b) */

/* Función del apartado b) para la colocación actual. */
float Distancia(void)
{
    float aux = 0;   /* acumulador de la suma */
    int i;
    for (i = 1; i < n; i++)
        /* CAMBIO: el libro usa fabs (de math.h) con enteros; abs da lo mismo */
        aux = aux + abs(Torres[i] - i) + abs(Torres[i] + i);
    return aux;
}

/* Copia x en y. */
void Copia(int x[n], int y[n])
{
    int i;
    for (i = 1; i < n; i++)
        y[i] = x[i];
}

void Inicializa(void)
{
    int i;
    for (i = 1; i < n; i++)
    {
        Col[i] = True;
        Torres[i] = 0;
    }
    DistanciaOptima = 32767;   /* "infinito": cualquier solución lo mejora */
}

void EscribeSolucion(void)
{
    int i;
    puts("\n Solución\n");
    for (i = 1; i <= N; i++)
        printf("\t Torre %d en fila %d \n", i, Torres[i]);
}

/* Esquema de mejor solución: recorre todas las colocaciones (una torre por
   fila, columnas distintas) y guarda la de menor distancia. Anota, Borra y
   Aceptable van escritas dentro por ser triviales. */
void EnsayaTodasLasTorres(int i)
{
    int j = 0;   /* columna que se prueba */
    do
    {
        j++;
        if (Col[j])
        {
            Col[j] = False;   /* anota */
            Torres[i] = j;
            if (i < N)
                EnsayaTodasLasTorres(i + 1);
            else
            {
                DistanciaActual = Distancia();
                Cont++;
                if (DistanciaActual < DistanciaOptima)
                {
                    Copia(Torres, Optimo);
                    DistanciaOptima = DistanciaActual;
                }
            }
            Col[j] = True;    /* borra anotación */
            Torres[i] = 0;
        }
    } while (j < 8);
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    Inicializa();
    EnsayaTodasLasTorres(1);
    Copia(Optimo, Torres);   /* EscribeSolucion muestra Torres */
    printf("numero de soluciones %10.0f \n", Cont);
    EscribeSolucion();
    return 0;
}
