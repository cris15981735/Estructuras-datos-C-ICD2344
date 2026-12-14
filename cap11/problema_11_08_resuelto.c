/*
 * Problema 11.8 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 258-260
 *
 * Enunciado:
 *   Implementar una cola de prioridad mediante un array de colas.
 *
 * Análisis (libro): estructura con el número máximo de prioridades (NP) y
 * un array de colas. Máximo 12 prioridades. Cada trabajo tiene un nombre
 * (hasta 20 caracteres) y una prioridad entre 1 y 12; los de prioridad i
 * van, en orden FIFO, a la cola de la posición i-1. Se usan las primitivas
 * de una cola declarada antes (el libro pone '#include "cola.h".....').
 *
 * Correcciones:
 *   - PrimeroCp declara "Icola" y usa "ICola" (no compila).
 *   - Llama a EsvaciaC y BorraC, que en la cola del 11.2 solo son
 *     prototipos (las funciones son EsVaciaC y BorrarC): no enlaza. Se
 *     llaman las del 11.2.
 *   - AnadeCp acepta prioridades con "(1 < t.prioridad)": rechaza la
 *     prioridad 1, que el análisis admite. Es "1 <= t.prioridad".
 * OBSERVACIÓN: los prototipos AnadeCP y EsvaciaCp no coinciden con las
 *   definiciones AnadeCp y EsVaciaCP; compila porque no se usan.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>            /* AÑADIDO: strcpy en el main de prueba */

#define Maxprio 12             /* número de prioridades */
typedef struct
{
    int prioridad;             /* 1 (más urgente) .. Maxprio */
    char NombreT[20];          /* nombre del trabajo */
} Trabajo;

typedef Trabajo TipoElemento;
/*
       Gestión de una cola
*/
/* DEPENDENCIA: cola del problema 11.2 (el libro pone #include "cola.h") */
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

typedef struct
{
    int NP;                    /* número de prioridades */
    Cola colas[Maxprio];       /* colas[i-1]: trabajos de prioridad i */
} ColaPrioridad;

void VaciaCp(ColaPrioridad *cp);
void AnadeCP(ColaPrioridad *cp, Trabajo t);
Trabajo PrimeroCp(ColaPrioridad cp);
void BorrarCp(ColaPrioridad *cp);
int EsvaciaCp(ColaPrioridad cp);

void VaciaCp(ColaPrioridad *cp)
{
    int j;
    cp->NP = Maxprio;
    for (j = 0; j < Maxprio; j++)
        VaciaC(&(cp->colas[j]));
}

void AnadeCp(ColaPrioridad *cp, Trabajo t)
{
    if ((1 <= t.prioridad) && (t.prioridad <= cp->NP))   /* CORRECCIÓN: el libro pone 1 < */
        AnadeC(&cp->colas[t.prioridad - 1], t);
    else
        puts("Trabajo con prioridad fuera de rango");
}

Trabajo PrimeroCp(ColaPrioridad cp)
{
    int i = 0, ICola = -1;     /* CORRECCIÓN: el libro declara Icola; ICola: primera cola no vacía */
    /* búsqueda de la primera cola no vacía */
    do
    {
        if (!EsVaciaC(cp.colas[i]))   /* CORRECCIÓN: EsvaciaC */
        {
            ICola = i;
            i = cp.NP;         /* termina el bucle */
        }
        else
            i++;
    } while (i < cp.NP);
    if (ICola == -1)
    {
        puts("Cola de prioridades vacía");
        exit(1);
    }
    return PrimeroC((cp.colas[ICola]));
}

void BorrarCp(ColaPrioridad *cp)
{
    int i = 0, ICola = -1;
    /* búsqueda de la primera cola no vacía */
    do
    {
        if (!EsVaciaC(cp->colas[i]))  /* CORRECCIÓN: EsvaciaC */
        {
            ICola = i;
            i = cp->NP;        /* termina el bucle */
        }
        else
            i++;
    } while (i < cp->NP);
    if (ICola == -1)
    {
        puts("Cola de prioridades vacía");
        exit(1);
    }
    BorrarC(&(cp->colas[ICola]));     /* CORRECCIÓN: BorraC */
}

int EsVaciaCP(ColaPrioridad cp)
{
    int i = 0;
    while (EsVaciaC(cp.colas[i]) && i < cp.NP - 1)   /* CORRECCIÓN: EsvaciaC */
        i++;
    return EsVaciaC(cp.colas[i]);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    ColaPrioridad cp;
    Trabajo t;
    const char *nombres[] = {"copia", "imprimir", "compilar", "correo", "backup"};
    int prios[] = {5, 1, 5, 2, 13};    /* 13: fuera de rango */
    int k;
    VaciaCp(&cp);
    for (k = 0; k < 5; k++)
    {
        t.prioridad = prios[k];
        strcpy(t.NombreT, nombres[k]);
        AnadeCp(&cp, t);
    }
    while (!EsVaciaCP(cp))     /* imprimir(1) correo(2) copia(5) compilar(5) */
    {
        t = PrimeroCp(cp);
        printf("%s (%d)\n", t.NombreT, t.prioridad);
        BorrarCp(&cp);
    }
    return 0;
}
