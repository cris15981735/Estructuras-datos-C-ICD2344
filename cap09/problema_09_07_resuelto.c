/*
 * Problema 9.7 (resuelto) - Capítulo 9, "Problemas avanzados"
 * Páginas 213-217
 *
 * Enunciado:
 *   Escribir un programa que permita tratar matrices esparcidas, mediante
 *   listas. Una matriz esparcida es aquella que tiene muchos datos iguales.
 *   En nuestro caso se supone que los datos iguales son el cero.
 *
 * Análisis (libro): la matriz se guarda en listas multienlazadas
 * circulares. Cada nodo tiene Info (valor), F y C (fila y columna), SigF
 * (siguiente nodo con dato en la columna C) y SigC (siguiente nodo con dato
 * en la fila F). Filas 1..MaxF y columnas 1..MaxC; se añaden una fila 0 y
 * una columna 0 ficticias para facilitar las búsquedas. Los ceros no se
 * guardan. Ejemplo del libro (la figura de su representación no se
 * transcribe):
 *      3   0   2
 *     -1   0   0
 *      0   0   5
 *   - EAF / EAC: devuelven el nodo que precede en la fila F (columna C) a
 *     la posición donde estaría el nodo (F, C).
 *   - Borrar / Insertar: quitan o ponen un nodo conociendo sus anteriores
 *     en la fila y en la columna.
 *   - CreaMatriz: crea la matriz vacía (fila 0 y columna 0).
 *   - Asignar: A[i][j] = x.  Leer: devuelve A[i][j] (0 si no hay nodo).
 *
 * Correcciones:
 *   - EAC: "if (P->F > = F)" no compila; es ">=".
 *   - Asignar: se añaden llaves al if interno (mismo significado; evita el
 *     aviso de "else" ambiguo).
 * AÑADIDO: main de prueba con la matriz del ejemplo (el libro no da main).
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MaxF 4                 /* filas 1..MaxF */
#define MaxC 4                 /* columnas 1..MaxC */
typedef int Telemento;
typedef struct mat
{
    Telemento Info;            /* valor A[F][C] (distinto de 0) */
    int F, C;                  /* fila y columna; 0 en los nodos ficticios */
    struct mat *SigF, *SigC;   /* siguiente en la columna / siguiente en la fila */
} Matriz;

/* Devuelve el nodo de la fila F que precede a la posición de la columna C */
Matriz *EAF(Matriz *A, int F, int C)
{   /* 1 <= F <= MaxF, 1 <= C <= MaxC */
    Matriz *P, *Pant, *Psig;   /* nodo actual, anterior y siguiente en la fila */
    P = A;
    while (P->F < F)
        P = P->SigF;           /* P apunta a la fila F (columna 0) */
    Pant = P;
    Psig = P->SigC;            /* Pant va por detrás de P, y Psig por delante */
    while ((P->C < C) && (Psig->C != 0))
    {   /* Si la columna es 0, he dado la vuelta */
        Pant = P;
        P = Psig;
        Psig = Psig->SigC;
    }
    if (P->C < C)
        return P;
    else
        return Pant;
}

/* Encuentra anterior en la columna C a la posición de la fila F */
Matriz *EAC(Matriz *A, int F, int C)
{   /* 1 <= F <= MaxF, 1 <= C <= MaxC */
    Matriz *P, *Pant, *Psig;
    P = A;
    while (P->C < C)
        P = P->SigC;           /* P apunta a la columna C (fila 0) */
    Pant = P;
    Psig = P->SigF;
    while ((P->F < F) && (Psig->F != 0))
    {
        Pant = P;
        P = Psig;
        Psig = Psig->SigF;
    }
    if (P->F >= F)             /* CORRECCIÓN: el libro pone "> =" */
        return Pant;
    else
        return P;
}

/* Borra un nodo sabiendo que el anterior en la fila es P y en la columna es Q */
void Borrar(Matriz *P, Matriz *Q, Telemento *x)
{
    Matriz *Aux;               /* nodo que se borra */
    Aux = P->SigC;
    P->SigC = Aux->SigC;
    Q->SigF = Aux->SigF;
    *x = Aux->Info;
    free(Aux);
}

/* Inserta un nodo dados P anterior en fila y Q anterior en columna */
void Insertar(Matriz *P, Matriz *Q, Telemento x)
{
    Matriz *Aux;               /* nodo nuevo */
    Aux = (Matriz *)malloc(sizeof(Matriz));
    Aux->Info = x;
    Aux->F = P->F;
    Aux->C = Q->C;
    Aux->SigC = P->SigC;
    Aux->SigF = Q->SigF;
    P->SigC = Aux;
    Q->SigF = Aux;
}

/* Crea la matriz sin ningún dato: nodo (0,0), fila 0 y columna 0 */
void CreaMatriz(Matriz **A)
{
    int i;
    Matriz *Aux, *Aux1;        /* último nodo enlazado y nodo nuevo */
    Aux = (Matriz *)malloc(sizeof(Matriz));
    Aux->F = 0;
    Aux->C = 0;
    *A = Aux;                  /* nodo (0,0) */
    for (i = 1; i <= MaxC; i++)
    {   /* fila 0: cabeceras de columna (columna vacía: apunta a sí misma) */
        Aux1 = (Matriz *)malloc(sizeof(Matriz));
        Aux1->F = 0;
        Aux1->C = i;
        Aux1->SigF = Aux1;
        Aux->SigC = Aux1;
        Aux = Aux1;
    }
    Aux->SigC = *A;
    Aux = *A;
    for (i = 1; i <= MaxF; i++)
    {   /* Columna 0: cabeceras de fila (fila vacía: apunta a sí misma) */
        Aux1 = (Matriz *)malloc(sizeof(Matriz));
        Aux1->F = i;
        Aux1->C = 0;
        Aux1->SigC = Aux1;
        Aux->SigF = Aux1;
        Aux = Aux1;
    }
    Aux->SigF = *A;
}

/* A[i,j] = x */
void Asignar(Matriz *A, int i, int j, Telemento x)
{
    Matriz *P, *Q;             /* anteriores en la fila i y en la columna j */
    P = EAF(A, i, j);
    Q = EAC(A, i, j);
    if (P->SigC == Q->SigF)    /* está */
    {
        if (x == 0)
            Borrar(P, Q, &x);  /* un 0 no se guarda */
        else
            P->SigC->Info = x;
    }
    else if (x != 0)
        Insertar(P, Q, x);
}

/* Leer devuelve el elemento A[i,j] (0 si no hay nodo) */
Telemento Leer(Matriz *A, int i, int j)
{
    Matriz *P, *Q;
    P = EAF(A, i, j);
    Q = EAC(A, i, j);
    if (P->SigC == Q->SigF)
        return P->SigC->Info;
    else
        return 0;
}

/* AÑADIDO: escribe la matriz en forma natural */
void Muestra(Matriz *A)
{
    int i, j;
    for (i = 1; i <= MaxF; i++)
    {
        for (j = 1; j <= MaxC; j++)
            printf("%4d", Leer(A, i, j));
        printf("\n");
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Matriz *A;
    int ej[3][3] = {{3, 0, 2}, {-1, 0, 0}, {0, 0, 5}};   /* ejemplo del libro */
    int i, j;
    CreaMatriz(&A);
    for (i = 1; i <= 3; i++)
        for (j = 1; j <= 3; j++)
            Asignar(A, i, j, ej[i - 1][j - 1]);
    Muestra(A);
    printf("\n");
    Asignar(A, 1, 1, 0);       /* borra un nodo */
    Asignar(A, 3, 3, 7);       /* cambia un valor */
    Asignar(A, 4, 2, 9);       /* inserta en fila y columna vacías */
    Muestra(A);
    return 0;
}
