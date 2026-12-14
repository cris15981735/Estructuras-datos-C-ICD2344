/*
 * Problema 3.9 (resuelto) - Capítulo 3, "Problemas avanzados"
 * Páginas 47-48
 *
 * Enunciado:
 *   Escribir las primitivas de gestión de una cola implementada con un array
 *   no circular.
 *
 * El libro da las primitivas sin main. Se añade un main de prueba (AÑADIDO).
 * Correcciones (el código del libro no funciona tal cual):
 *   - "MÁXIMO" (con tilde) no es un identificador válido: se usa MAXIMO.
 *   - En EstallenaC el bucle era for (i = C->frente; C->final; i++): la
 *     condición no depende de i, así que no termina y se sale del array.
 *     Se usa i <= C->final, que es lo que describe el análisis.
 */
#include <stdlib.h>
#include <stdio.h>

#define MAXIMO 100   /* capacidad del array */

typedef char TipoElemento;   /* tipo de los datos guardados */

/* Cola sobre array no circular: frente es el índice del primero y final el
   del último. Vacía cuando final < frente. */
typedef struct
{
    TipoElemento A[MAXIMO];
    int frente, final;
} Cola;

void VaciaC(Cola *C);
void AnadeC(Cola *C, TipoElemento e);
void BorraC(Cola *C);
TipoElemento PrimeroC(Cola C);
int EsvaciaC(Cola C);
int EstallenaC(Cola *C);

/* Cola vacía: frente 0 y final -1. */
void VaciaC(Cola *C)
{
    C->frente = 0;
    C->final = -1;
}

/* Añade e al final. EstallenaC puede antes desplazar los datos al inicio. */
void AnadeC(Cola *C, TipoElemento e)
{
    if (EstallenaC(C))
    {
        puts("Cola completa");
        exit(1);
    }
    C->final++;
    C->A[C->final] = e;
}

/* Quita el primero: basta con avanzar frente (el hueco queda a la izquierda). */
void BorraC(Cola *C)
{
    if (EsvaciaC(*C))
    {
        puts("Se intenta sacar un elemento en C vacía");
        exit(1);
    }
    C->frente++;
}

int EsvaciaC(Cola C)
{
    return C.final < C.frente;
}

/* Decide si la cola está llena. Si final llegó al tope pero hay hueco al
   inicio (frente != 0), primero corre los elementos hacia la posición 0
   ("cola con reestructuración"). Recibe puntero porque puede modificarla. */
int EstallenaC(Cola *C)
{
    int i;   /* posición del elemento que se desplaza */
    if (C->final == MAXIMO - 1 && C->frente != 0)   /* CORRECCIÓN: MÁXIMO */
    {
        for (i = C->frente; i <= C->final; i++)     /* CORRECCIÓN: condición */
            C->A[i - C->frente] = C->A[i];
        C->final -= C->frente;
        C->frente = 0;
    }
    return C->final == MAXIMO - 1;
}

/* Devuelve el primero sin quitarlo. */
TipoElemento PrimeroC(Cola C)
{
    if (EsvaciaC(C))
    {
        puts(" Error de ejecución, C vacía");
        exit(1);
    }
    return C.A[C.frente];
}

/* AÑADIDO: main de prueba, no está en el libro.
   Llena la cola, saca dos y añade dos más para forzar la reestructuración. */
int main(void)
{
    Cola C;   /* cola de prueba */
    int k;    /* contador */

    VaciaC(&C);
    for (k = 0; k < MAXIMO; k++)
        AnadeC(&C, (char) ('a' + k % 26));
    BorraC(&C);
    BorraC(&C);
    AnadeC(&C, 'X');   /* aquí EstallenaC desplaza los datos */
    AnadeC(&C, 'Y');
    printf("frente=%d final=%d primero=%c ultimo=%c\n",
           C.frente, C.final, PrimeroC(C), C.A[C.final]);
    return 0;
}
