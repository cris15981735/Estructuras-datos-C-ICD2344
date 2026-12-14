/*
 * Problema 10.7 (resuelto) - Capítulo 10, "Problemas resueltos avanzados"
 * Páginas 237-241
 *
 * Enunciado:
 *   Escribir una función rescursiva sin parámetros y otra no recursiva que
 *   resuelva el problema de encontrar todas las soluciones al problema del
 *   caballo en un tablero de dimensiones n*n (n dato). (Problema 4.1).
 *
 * Análisis (libro):
 *   Recursiva sin parámetros (ensayartodas): x, y (posición) e i (número de
 *   salto) pasan a ser globales. Se prueban los 8 movimientos: se suman los
 *   desplazamientos a x, y y al terminar la posibilidad se restan; i sube
 *   al llamar y baja al volver. Un movimiento es aceptable si cae dentro del
 *   tablero en una casilla libre; anotar es poner i en la casilla y borrar
 *   es volver a 0.
 *   No recursiva (ensayartodasnr): pila de elementos con Estado (uno o dos)
 *   y Posibilidad (-1..7).
 *   - Estado uno: busca el siguiente movimiento aceptable a partir de
 *     Posibilidad. Si lo hay se anota y, si es solución, se apila (dos,
 *     Posibilidad) e i++; si no, se apilan (uno, Posibilidad) para seguir
 *     luego con el siguiente movimiento, (dos, Posibilidad) para borrar la
 *     anotación y (uno, -1) para empezar otro nivel, e i++.
 *   - Estado dos: borra la anotación, deshace el movimiento y hace i--.
 *     (i también se incrementa al encontrar una solución, para tratar igual
 *     la vuelta de la recursividad y la solución.)
 *
 * Correcciones:
 *   - "Tablero [x] [y] = 0" sin ';' (no compila).
 *   - "Estados Estado;" y "elemento" sin "struct" son C++: se usa typedef.
 *   - Se quitan los ';' sobrantes tras las llaves de Escribesolucion
 *     (-pedantic).
 * CAMBIO: "void main" pasa a "int main"; se comprueba lo que devuelve
 *   scanf y que n esté entre 1 y 8 (el tablero es de 8x8).
 * OBSERVACIÓN: Contador no se reinicia entre las dos funciones: la
 *   recursiva sigue numerando donde terminó la no recursiva. Se conserva.
 * OBSERVACIÓN: nn (8) se define pero no se usa.
 * Comprobado con n = 5: cada versión escribe 304 soluciones desde la
 *   esquina (0,0). Con n >= 6 el número de soluciones es enorme y tarda
 *   mucho.
 * AÑADIDO: la pila es la del 10.1 con elementos de tipo elemento.
 */
#include <stdio.h>
#include <stdlib.h>
#define nn 8

typedef enum Estados {uno, dos} Estados;   /* CORRECCIÓN: typedef */
typedef struct elemento
{
    Estados Estado;            /* uno: buscar movimiento; dos: deshacerlo */
    int Posibilidad;           /* último movimiento probado (-1..7) */
} elemento;

/* DEPENDENCIA: pila del problema 10.1 con elementos de tipo elemento */
typedef elemento TipoElemento;
typedef struct UnNodo
{
    TipoElemento e;            /* dato */
    struct UnNodo *sig;        /* nodo de debajo */
} Nodo;
typedef Nodo Pila;             /* la pila es un puntero a su cima */

int EsVaciaP(Pila *P)
{
    return P == NULL;
}

void VaciaP(Pila **P)
{
    *P = NULL;
}

/* Añade e en la cima (primer nodo de la lista) */
void AnadeP(Pila **P, TipoElemento e)
{
    Nodo *NuevoNodo;
    NuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    NuevoNodo->e = e;
    NuevoNodo->sig = (*P);
    *P = NuevoNodo;
}

/* Devuelve la cima sin quitarla */
TipoElemento PrimeroP(Pila *P)
{
    TipoElemento Aux;
    if (EsVaciaP(P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    Aux = P->e;
    return Aux;
}

/* Quita la cima */
void BorrarP(Pila **P)
{
    Pila *NuevoNodo;           /* nodo que se libera */
    if (EsVaciaP(*P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    NuevoNodo = (*P);
    (*P) = NuevoNodo->sig;
    free(NuevoNodo);
}
/* FIN DEPENDENCIA */

int Contador, i, j, x, y;      /* nº de solución, salto actual, índice, posición */
int DespX[8], DespY[8];        /* desplazamientos de los 8 saltos del caballo */
int Tablero[8][8], n, nCuadrado;   /* tablero (0 libre), lado y n*n */

void Escribesolucion(void)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%5d", Tablero[i][j]);
        printf("\n");
    }
    printf("solución %3d\n", Contador);
}

void ensayartodas(void)
{
    int Posibilidad = -1;      /* movimiento que se prueba */
    do
    {
        Posibilidad++;
        x += DespX[Posibilidad];
        y += DespY[Posibilidad];
        if ((x < n) && (y < n) && (x >= 0) && (y >= 0))
            if (Tablero[x][y] == 0)
            {
                Tablero[x][y] = i;   /* anotar */
                if (i < nCuadrado)
                {
                    i++;
                    ensayartodas();
                    i--;
                }
                else
                {
                    Escribesolucion();
                    Contador++;
                }
                Tablero[x][y] = 0;   /* borrar anotación (CORRECCIÓN: faltaba ';') */
            }
        x -= DespX[Posibilidad];     /* deshacer el movimiento */
        y -= DespY[Posibilidad];
    } while (Posibilidad < 8 - 1);
}

void ensayartodasnr(void)
{
    int Posibilidad, colocado; /* movimiento actual; 1 si es aceptable */
    Pila *P;
    elemento e, e1;
    VaciaP(&P);
    e.Posibilidad = -1;
    e.Estado = uno;
    AnadeP(&P, e);
    while (!EsVaciaP(P))
    {
        e1 = PrimeroP(P);
        BorrarP(&P);
        e = e1;
        switch (e.Estado)
        {
        case uno:
        {
            Posibilidad = e.Posibilidad;
            colocado = 0;
            while (!colocado && (Posibilidad < 8 - 1))   /* siguiente movimiento aceptable */
            {
                Posibilidad++;
                x += DespX[Posibilidad];
                y += DespY[Posibilidad];
                if ((x < n) && (y < n) && (x >= 0) && (y >= 0))
                    if (Tablero[x][y] == 0)
                        colocado = 1;
                if (!colocado)
                {
                    x -= DespX[Posibilidad];
                    y -= DespY[Posibilidad];
                }
            }
            if (colocado)
            {
                Tablero[x][y] = i;
                if (i == nCuadrado)
                {
                    Escribesolucion();
                    Contador++;
                    e.Estado = dos;
                    e.Posibilidad = Posibilidad;
                    i++;   /* se pone para no distinguir entre la vuelta de ensayar y solución */
                    AnadeP(&P, e);
                }
                else
                {
                    e.Estado = uno;           /* luego: seguir con el siguiente movimiento */
                    e.Posibilidad = Posibilidad;
                    AnadeP(&P, e);
                    e.Estado = dos;           /* luego: borrar esta anotación */
                    e.Posibilidad = Posibilidad;
                    AnadeP(&P, e);
                    e.Estado = uno;           /* ahora: siguiente salto */
                    e.Posibilidad = -1;
                    AnadeP(&P, e);
                    i++;
                }
            }
            break;
        }
        case dos:
        {
            Posibilidad = e.Posibilidad;
            Tablero[x][y] = 0;
            i--;
            x -= DespX[Posibilidad];
            y -= DespY[Posibilidad];
        }
        }
    }
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    printf("valor de n ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 8)   /* CAMBIO: validación */
        return 1;
    nCuadrado = n * n;
    DespX[0] = 2;  DespY[0] = 1;  DespX[1] = 1;  DespY[1] = 2;
    DespX[2] = -1; DespY[2] = 2;  DespX[3] = -2; DespY[3] = 1;
    DespX[4] = -2; DespY[4] = -1; DespX[5] = -1; DespY[5] = -2;
    DespX[6] = 1;  DespY[6] = -2; DespX[7] = 2;  DespY[7] = -1;
    Contador = 1;
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            Tablero[i][j] = 0;
    Tablero[0][0] = 1;         /* el caballo empieza en la esquina */
    i = 2;
    x = 0;
    y = 0;
    ensayartodasnr();
    ensayartodas();
    return 0;
}
