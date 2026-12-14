/*
 * Problema 9.8 (resuelto) - Capítulo 9, "Problemas avanzados"
 * Páginas 217-219
 *
 * Enunciado:
 *   Usando la matriz esparcida del ejericio anterior, escribir una función
 *   que permita multiplicar una fila por un número y funciones que
 *   permitan, intercambiar filas o columnas, sumar o multiplicar matrices
 *   así como leer y escribir matrices.
 *
 * Análisis (libro): MultiplicaFila usa EAF, EAC y Borrar moviéndose por
 * punteros (si el valor es 0 borra toda la fila); el resto usa Asignar y
 * Leer: Suma, Multiplica (algoritmo clásico), IntercambiaFilas,
 * IntercambiaColumnas, LeeMatriz (del teclado) y EscribeMatriz.
 *
 * Correcciones:
 *   - MultiplicaFila con Valor 0: tras Borrar(P, R, &x), que libera el nodo
 *     Q, hace Q = Q->SigC (usa memoria ya liberada). Como Borrar deja en
 *     P->SigC el siguiente de la fila, se usa Q = P->SigC.
 * OBSERVACIÓN: IntercambiaColumnas recorre las filas con i <= MaxC (debería
 *   ser MaxF) y Multiplica usa k <= MaxC. Con MaxF = MaxC = 4 da igual. Se
 *   conserva.
 * AÑADIDO: main de prueba. Lee dos matrices 4x4 de la entrada, por filas.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: matriz esparcida del problema 9.7 (con su corrección) */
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
/* FIN DEPENDENCIA */

/* Multiplica una fila F de la matriz por un valor */
void MultiplicaFila(Matriz *A, int F, int Valor)
{
    Matriz *P, *Q, *R;         /* cabecera de la fila, nodo actual y anterior en su columna */
    Telemento x;               /* valor borrado (no se usa) */
    P = EAF(A, F, 0);          /* con C = 0 devuelve la cabecera de la fila F */
    Q = P->SigC;
    if (Valor != 0)
        while (Q->C > 0)       /* hasta volver a la cabecera (columna 0) */
        {
            Q->Info = Q->Info * Valor;
            Q = Q->SigC;
        }
    else
        while (Q->C > 0)       /* multiplicar por 0: se borra toda la fila */
        {
            R = EAC(A, F, Q->C);
            Borrar(P, R, &x);
            Q = P->SigC;       /* CORRECCIÓN: el libro pone Q = Q->SigC (Q ya liberado) */
        }
}

void Suma(Matriz *A, Matriz *B, Matriz **C)
{
    int i, j;
    Telemento x;
    CreaMatriz(C);
    for (i = 1; i <= MaxF; i++)
        for (j = 1; j <= MaxC; j++)
        {
            x = Leer(A, i, j) + Leer(B, i, j);
            Asignar(*C, i, j, x);
        }
}

void Multiplica(Matriz *A, Matriz *B, Matriz **C)
{
    int i, j, k;
    Telemento x;               /* acumula el producto escalar fila i por columna j */
    CreaMatriz(C);
    for (i = 1; i <= MaxF; i++)
        for (j = 1; j <= MaxC; j++)
        {
            x = 0;
            for (k = 1; k <= MaxC; k++)
                x += Leer(A, i, k) * Leer(B, k, j);
            Asignar(*C, i, j, x);
        }
}

void IntercambiaFilas(Matriz *A, int f1, int f2)
{
    int j;
    Telemento x, y;
    for (j = 1; j <= MaxC; j++)
    {
        x = Leer(A, f1, j);
        y = Leer(A, f2, j);
        Asignar(A, f1, j, y);
        Asignar(A, f2, j, x);
    }
}

void IntercambiaColumnas(Matriz *A, int c1, int c2)
{
    int i;
    Telemento x, y;
    for (i = 1; i <= MaxC; i++)   /* OBSERVACIÓN: debería ser MaxF */
    {
        x = Leer(A, i, c1);
        y = Leer(A, i, c2);
        Asignar(A, i, c1, y);
        Asignar(A, i, c2, x);
    }
}

void EscribeMatriz(Matriz *A)
{
    int i, j;
    Telemento x;
    for (i = 1; i <= MaxF; i++)
        for (j = 1; j <= MaxC; j++)
        {
            x = Leer(A, i, j);
            printf("A[%2d,%2d]=%3d\n", i, j, x);
        }
}

void LeeMatriz(Matriz **A)
{
    int i, j;
    Telemento x;
    CreaMatriz(A);
    for (i = 1; i <= MaxF; i++)
        for (j = 1; j <= MaxC; j++)
        {
            printf("dato %d %d ", i, j);
            if (scanf("%d", &x) != 1)   /* AÑADIDO: sin dato, se toma 0 */
                x = 0;
            Asignar(*A, i, j, x);
        }
}

/* AÑADIDO: escribe la matriz en forma natural (más compacta que EscribeMatriz) */
void Muestra(const char *nombre, Matriz *A)
{
    int i, j;
    printf("%s:\n", nombre);
    for (i = 1; i <= MaxF; i++)
    {
        for (j = 1; j <= MaxC; j++)
            printf("%5d", Leer(A, i, j));
        printf("\n");
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Matriz *A, *B, *C;
    LeeMatriz(&A);
    LeeMatriz(&B);
    printf("\n");
    EscribeMatriz(A);
    Muestra("A", A);
    Muestra("B", B);
    Suma(A, B, &C);
    Muestra("A + B", C);
    Multiplica(A, B, &C);
    Muestra("A * B", C);
    IntercambiaFilas(A, 1, 2);
    Muestra("A con filas 1 y 2 intercambiadas", A);
    IntercambiaColumnas(A, 1, 4);
    Muestra("... y columnas 1 y 4 intercambiadas", A);
    MultiplicaFila(A, 1, 3);
    Muestra("... y fila 1 por 3", A);
    MultiplicaFila(A, 1, 0);
    Muestra("... y fila 1 por 0", A);
    return 0;
}
