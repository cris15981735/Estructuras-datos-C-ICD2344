/*
 * Problema 11.6 (resuelto) - Capítulo 11, "Problemas básicos"
 * Página 257
 *
 * Enunciado:
 *   Escribir un programa que lea una línea de la entrada y determine si la
 *   frase leída es palíndroma. Una frase se dice que es palíndroma, si se
 *   puede leer lo mismo de izquierda a derecha y de derecha a izquierda,
 *   una vez eliminados los blancos.
 *
 * Análisis (libro): ejemplo: "dabale arroz a la zorra el abad". Cada
 * carácter que no sea blanco se añade a la vez a una pila y a una cola; al
 * sacarlos de ambas a la vez, la pila los da al revés y la cola en orden:
 * si todos coinciden, la frase es palíndroma. SonIguales compara pila y
 * cola; palindroma lee la frase. La pila es la del 10.1.
 *
 * Correcciones:
 *   - El bucle de lectura compara con ' \n' (espacio + salto de línea),
 *     una constante de dos caracteres que nunca es igual a lo leído: el
 *     bucle no termina. Es '\n'.
 * CAMBIO: ch pasa de char a int y el bucle también para en EOF (si la
 *   entrada termina sin salto de línea).
 * AÑADIDO: main que llama a palindroma y escribe el resultado; typedef
 *   TipoDato (el libro lo usa sin declararlo).
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: pila del 10.1 y cola del 11.2, ambas con elementos char */
typedef char TipoElemento;
typedef TipoElemento TipoDato; /* AÑADIDO */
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

typedef struct nodoCola
{
    TipoElemento e;            /* dato */
    struct nodoCola *sig;      /* siguiente (hacia el final) */
} NodoCola;                    /* CORRECCIÓN 11.2: faltaba typedef */

typedef struct
{
    NodoCola *Frente, *Final;  /* primer y último nodo */
} Cola;

void VaciaC(Cola *C);
void AnadeC(Cola *C, TipoElemento e);
void BorraC(Cola *C);
TipoElemento PrimeroC(Cola C);
int EsvaciaC(Cola C);

void VaciaC(Cola *C)
{
    C->Frente = NULL;
    C->Final = NULL;
}

int EsVaciaC(Cola C)
{
    return (C.Frente == NULL);
}

/* Añade e al final */
void AnadeC(Cola *C, TipoElemento e)
{
    NodoCola *a;               /* nodo nuevo */
    a = (NodoCola *)malloc(sizeof(NodoCola));
    a->e = e;
    a->sig = NULL;
    if (EsVaciaC(*C))
        C->Frente = a;         /* cola vacía: también es el primero */
    else
        C->Final->sig = a;
    C->Final = a;
}

/* Quita el primero */
void BorrarC(Cola *C)
{
    NodoCola *a;               /* nodo que se libera */
    if (!EsVaciaC(*C))
    {
        a = C->Frente;
        C->Frente = C->Frente->sig;
        if (C->Frente == NULL)
            C->Final = NULL;
        free(a);
    }
    else
    {
        puts("Error eliminacion de una cola vacía");
        exit(-1);
    }
}

TipoElemento PrimeroC(Cola C)
{
    if (EsVaciaC(C))
    {
        puts("Error: cola vacía");
        exit(-1);
    }
    return (C.Frente->e);
}
/* FIN DEPENDENCIA */

int SonIguales(Pila *P, Cola C)
{
    int sw = 1;                /* 1 mientras coinciden */
    TipoDato e, e1;            /* carácter de la pila y de la cola */
    while (!EsVaciaP(P) && !EsVaciaC(C) && sw)
    {
        e = PrimeroP(P);
        BorrarP(&P);
        e1 = PrimeroC(C);
        BorrarC(&C);
        sw = (e == e1);
    }
    return (sw && EsVaciaP(P) && EsVaciaC(C));
}

int palindroma(void)
{
    Pila *P;
    Cola C;
    int ch;                    /* CAMBIO: int para poder comparar con EOF */
    puts(" frase a comprobar que es palindroma");
    VaciaP(&P);
    VaciaC(&C);
    for (; (ch = getchar()) != '\n' && ch != EOF;)   /* CORRECCIÓN: ' \n'; CAMBIO: EOF */
        if (ch != ' ')
        {
            AnadeP(&P, ch);
            AnadeC(&C, ch);
        }
    return (SonIguales(P, C));
}

/* AÑADIDO: main de prueba */
int main(void)
{
    if (palindroma())
        puts("es palíndroma");
    else
        puts("no es palíndroma");
    return 0;
}
