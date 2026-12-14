/*
 * Problema 5.14 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Páginas 110-113
 *
 * Enunciado:
 *   Escribir y analizar el método de ordenación RadixSort para ordenar
 *   números naturales postivos.
 *
 * Complejidad (según el libro): con d = 10 urnas y claves de k dígitos,
 *   O(k*n + k*d). Si las claves se ven como cadenas binarias de longitud
 *   log(n), k = log(n) y el tiempo es O(n log n). Rellena y Escribe son O(n).
 *
 * Cambios de portabilidad respecto al libro:
 *   - randomize() y random(k) -> srand(time(NULL)) y rand() % k.
 *   - void main(void) -> int main(void).
 * Correcciones:
 *   - "Nodo *Frente" sin struct (C++): se usa struct Nodo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define Max1 10    /* número de urnas: una por dígito 0..9 */
#define Max2 100   /* tamaño máximo del vector */

typedef int TipoDato;

struct Nodo
{
    TipoDato el;
    struct Nodo *sig;
};

/* Cola enlazada: se añade por Final y se saca por Frente. */
typedef struct
{
    struct Nodo *Frente;   /* CORRECCIÓN: antes "Nodo *" */
    struct Nodo *Final;
} Cola;

/* DEPENDENCIA: el libro remite al capítulo de listas para las primitivas
   de la cola y no las incluye aquí. Se incluyen versiones mínimas. */
void VaciaC(Cola *C)
{
    C->Frente = C->Final = NULL;
}
int EsVaciaC(Cola C)
{
    return C.Frente == NULL;
}
void AnadeC(Cola *C, TipoDato e)
{
    struct Nodo *nuevo = malloc(sizeof *nuevo);   /* nodo para e */
    if (nuevo == NULL)
        exit(1);
    nuevo->el = e;
    nuevo->sig = NULL;
    if (C->Final != NULL)
        C->Final->sig = nuevo;
    else
        C->Frente = nuevo;
    C->Final = nuevo;
}
TipoDato PrimeroC(Cola C)
{
    return C.Frente->el;
}
void BorrarC(Cola *C)
{
    struct Nodo *q = C->Frente;   /* nodo que se libera */
    C->Frente = q->sig;
    if (C->Frente == NULL)
        C->Final = NULL;
    free(q);
}
/* FIN DEPENDENCIA */

/* Pega la cola C1 detrás de C (sin copiar nodos: solo enlaza punteros). */
void EnlazarColas(Cola *C, Cola C1)
{
    if ((C->Frente != NULL) && (C1.Frente != NULL))
    {
        C->Final->sig = C1.Frente;
        C->Final = C1.Final;
    }
    else if (C1.Frente != NULL)   /* C vacía: el resultado es C1 */
    {
        C->Frente = C1.Frente;
        C->Final = C1.Final;
    }
}

/* Ordena por dígitos, de unidades a la cifra más alta. En cada pasada
   reparte los datos en 10 urnas según el dígito actual y luego los recoge
   en orden de urna. Como las urnas son colas (FIFO), se conserva el orden
   de la pasada anterior y el resultado queda ordenado. */
void RadixSort(TipoDato A[], int n)
{
    Cola U[Max1];   /* urnas */
    Cola C;         /* todas las urnas enlazadas */
    TipoDato Reg;   /* dato que se reparte */
    int j, i;       /* j: posición en A; i: urna */
    int Aux, Aux1;  /* Aux1: número de dígitos de 32767 (pasadas) */
    int Aux2;       /* copia del dato para sacar su dígito */
    int Exp;        /* 1, 10, 100...: peso del dígito de esta pasada */
    int Cont;       /* posición (desde 1) donde se devuelve cada dato */

    Aux = 32767;
    Aux1 = 0;
    /* cuenta el número de dígitos que tiene 32767 */
    while (Aux > 0)
    {
        Aux = Aux / 10;
        Aux1++;
    }
    Exp = 1;
    for (Aux = 1; Aux <= Aux1; Aux++)
    {
        for (i = 0; i <= Max1 - 1; i++)
            VaciaC(&(U[i]));
        for (j = 0; j < n; j++)
        {
            Aux2 = A[j];
            i = (Aux2 / Exp) % 10;   /* índice de la urna */
            Reg = A[j];
            AnadeC(&(U[i]), Reg);
        }
        Exp = Exp * 10;
        /* el frente y final de U[0] se enlazan con el resto */
        for (i = 1; i <= Max1 - 1; i++)
            EnlazarColas(&(U[0]), U[i]);
        C = U[0];
        Cont = 1;
        /* coloca de nuevo todos los elementos en el array A */
        while (!EsVaciaC(C))
        {
            A[Cont - 1] = PrimeroC(C);
            Cont++;
            BorrarC(&C);
        }
    }
}

/* Elige n al azar (0..Max2-1) y llena A con valores 0..Max2-1. */
void Rellena(TipoDato A[Max2], int *n)
{
    int i;
    srand((unsigned) time(NULL));   /* CAMBIO: antes randomize() */
    *n = rand() % Max2;             /* CAMBIO: antes random(Max2) */
    for (i = 0; i < (*n); i++)
        A[i] = rand() % Max2;
}

/* Escribe A, 10 por línea. */
void Escribe(TipoDato A[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        if ((i + 1) % 10 == 0)
            printf("%7d\n", A[i]);
        else
            printf("%7d", A[i]);
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    TipoDato a[Max2];   /* datos */
    int n;              /* cantidad de datos */
    Rellena(a, &n);
    Escribe(a, n);
    RadixSort(a, n);
    printf("\n datos ordenados\n");   /* AÑADIDO: '\n' inicial */
    Escribe(a, n);
    printf("\n");
    return 0;
}
