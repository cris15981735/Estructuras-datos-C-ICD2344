/*
 * Problema 11.5 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 255-257
 *
 * Enunciado:
 *   Una variante del conocido problema de José es el siguiente. Determinar
 *   los últimos datos que quedan de una lista inicial de n> 5 números
 *   sometida al siguiente algoritmo:
 *     Se inicializa n1 a 3.
 *     Se retiran de la lista los números que ocupan las posiciones 2, 2+n1,
 *     2+2*n1, 2+3*n1,..., etc.
 *     Se incrementa n1 en una unidad.
 *     Si quedan en la lista menos de n1 elementos se para, en otro caso se
 *     itera.
 *
 * Análisis (libro): se usa una cola (11.1, 11.2 u 11.3). n es el número de
 * datos de la cola en cada vuelta y n2 cuenta los que quedan. n y los datos
 * se generan aleatoriamente. En cada vuelta se sacan los n datos: los de
 * posición i con i % n1 == 2 se retiran y el resto se vuelve a meter.
 * mostrarCola escribe la cola al terminar.
 *
 * Correcciones:
 *   - "while (n1 <= n))" tiene un paréntesis de más (no compila).
 * CAMBIO: "void main()" pasa a "int main(void)"; randomize() y random(n)
 *   pasan a srand(time(NULL)) y rand() % n.
 * OBSERVACIÓN: n se genera como 1 + random(500), así que puede ser menor
 *   que 5 aunque el enunciado pide n > 5. Se conserva.
 * DEPENDENCIA: se usa la cola del 11.2 (lista enlazada) con datos int.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* DEPENDENCIA: cola del problema 11.2 (con su corrección) */
typedef int TipoElemento;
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

void mostrarCola(Cola *C)
{
    /* muestra los elementos de una cola que se le pase como parámetro (la vacía) */
    TipoElemento e;
    while (!EsVaciaC(*C))
    {
        e = PrimeroC(*C);
        printf("%d ", e);
        BorrarC(C);
    }
}

int main(void)   /* CAMBIO: el libro pone void main() */
{
    Cola C;
    int n, n1, n2, n3, i;      /* datos en la cola, distancia, quedan, dato, posición */
    srand((unsigned)time(NULL));          /* CAMBIO: randomize() */
    n = 1 + rand() % 500;                 /* CAMBIO: random(500) */
    VaciaC(&C);
    for (i = 1; i <= n; i++)
        AnadeC(&C, 1 + rand() % 1024);    /* CAMBIO: random(1024) */
    n1 = 3;
    while (n1 <= n)            /* CORRECCIÓN: sobraba un ')' */
    {
        printf("\n Se quitan elementos a distancia %d ", n1);
        n2 = 0;                /* Contador de elementos que quedan */
        for (i = 1; i <= n; i++)
        {
            n3 = PrimeroC(C);
            BorrarC(&C);
            if (i % n1 == 2)
                printf("\t %d se quita.", n3);
            else
            {
                AnadeC(&C, n3);   /* se vuelve a meter en la cola */
                n2++;
            }
        }
        n = n2;
        n1++;
    }
    printf("\n Los números de la suerte: ");
    mostrarCola(&C);
    printf("\n");
    return 0;
}
