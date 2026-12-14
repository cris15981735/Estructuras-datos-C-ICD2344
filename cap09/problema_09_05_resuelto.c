/*
 * Problema 9.5 (resuelto) - Capítulo 9, "Problemas avanzados"
 * Páginas 207-210
 *
 * Enunciado:
 *   Escribir un programa que permita la manipulación de una lista ordenada
 *   doblemente enlazada cuyos elementos sean una serie de letras
 *   mayúsculas, y que permita inicializar la lista, leer números enteros,
 *   k, del teclado y ejecutar las siguientes operaciones:
 *     si k < 0 el programa termina.
 *     si k = 0 escribe la lista en orden descendente.
 *     si k = 1 escribe la lista ordenada ascendentemente.
 *     si k >= 2 busca el k_ésimo elemento de la lista empezando por el menor
 *     y
 *   - Si éste elemento no existe (la lista tiene menos de k elementos),
 *     genera una letra de forma aleatoria y la inserta en el lugar adecuado
 *     para que la lista no pierda su ordenación.
 *   - Si es una consonante suprime todas las consonantes que existan en la
 *     lista.
 *   - Si es una vocal no hace nada.
 *
 * Análisis (libro): lista doble ordenada con nodos cabecera y final. La
 * cabecera guarda un blanco (menor que cualquier mayúscula) y el final una
 * minúscula (mayor que cualquier mayúscula).
 *   - InicializarListaConCabecera: crea los dos nodos.
 *   - RecorreHacialaDerecha / RecorreHacialaIzquierda: escriben la lista
 *     ascendente / descendentemente.
 *   - BuscaEnLista: busca el elemento de la posición k.
 *   - InsertarEnListaOrdenada: inserta en orden.
 *   - BorrarConsonantes: borra todas las consonantes.
 *
 * Correcciones:
 *   - "ListaD *Ant, *Sig;" y los usos de ListaD y RegLD sin "struct" son
 *     C++; se añaden typedef.
 * CAMBIO: "void main" pasa a "int main"; randomize() y random(n) pasan a
 *   srand(time(NULL)) y rand() % n (se añade time.h).
 * AÑADIDO: se comprueba lo que devuelve scanf (si la entrada se acaba, el
 *   programa termina en vez de repetir el último k para siempre).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>   /* CAMBIO: para srand(time(NULL)) */

typedef struct ListaD ListaD;   /* CORRECCIÓN: en C hace falta el typedef */
typedef struct RegLD RegLD;
struct ListaD
{
    char el;                    /* letra */
    ListaD *Ant, *Sig;          /* anterior y siguiente */
};
struct RegLD
{
    ListaD *Cabecera, *Final;   /* nodos ficticios de los extremos */
};

void InicializarListaConCabecera(RegLD *Ld)
{
    (*Ld).Final = (ListaD *)malloc(sizeof(ListaD));
    (*Ld).Cabecera = (ListaD *)malloc(sizeof(ListaD));
    (*Ld).Final->el = 'a';      /* las minúsculas son mayores que cualquier mayúscula */
    (*Ld).Final->Ant = (*Ld).Cabecera;
    (*Ld).Final->Sig = NULL;
    (*Ld).Cabecera->el = ' ';   /* el blanco es menor que las mayúscula */
    (*Ld).Cabecera->Ant = NULL;
    (*Ld).Cabecera->Sig = (*Ld).Final;
}

void RecorreHacialaDerecha(RegLD Ld)
{
    ListaD *Actual;
    Actual = Ld.Cabecera->Sig;
    while (Actual != Ld.Final)
    {
        printf("%3c", Actual->el);
        Actual = Actual->Sig;
    }
}

void RecorreHacialaIzquierda(RegLD Ld)
{
    ListaD *Actual;
    Actual = Ld.Final->Ant;
    while (Actual != Ld.Cabecera)
    {
        printf("%3c", Actual->el);
        Actual = Actual->Ant;
    }
}

/* Busca el elemento de la posición k (el primero es la posición 1) */
void BuscaEnLista(RegLD Ld, int k, char *c, int *Encontrado)
{
    ListaD *Actual;
    int Contador = 1;           /* posición de Actual */
    Actual = Ld.Cabecera->Sig;
    while ((Contador < k) && (Actual != Ld.Final))
    {
        Actual = Actual->Sig;
        Contador++;
    }
    *Encontrado = (Contador == k) && (Actual != Ld.Final);
    if (*Encontrado)
        *c = Actual->el;
}

void InsertarEnListaOrdenada(RegLD Ld, char e)
{
    ListaD *nuevo, *Actual;
    Actual = Ld.Cabecera->Sig;
    while (Actual->el < e)      /* busca la posición de inserción en orden ascendente */
        Actual = Actual->Sig;   /* (el nodo final 'a' para la búsqueda) */
    /* hay que Insertar en la lista ordenada antes del puntero Actual */
    nuevo = (ListaD *)malloc(sizeof(ListaD));
    nuevo->el = e;
    nuevo->Sig = Actual;
    nuevo->Ant = Actual->Ant;
    Actual->Ant = nuevo;
    nuevo->Ant->Sig = nuevo;
}

int EsUnaVocal(char e)
{
    return (e == 'A' || e == 'E' || e == 'I' || e == 'O' || e == 'U');
}

void BorrarConsonantes(RegLD Ld)
{
    ListaD *Actual, *Auxiliar;  /* nodo actual y nodo que se borra */
    Actual = Ld.Cabecera->Sig;
    while (Actual != Ld.Final)
    {
        if (!EsUnaVocal(Actual->el))
        {   /* suprime la consonante */
            Auxiliar = Actual;
            Actual = Actual->Sig;
            Auxiliar->Ant->Sig = Auxiliar->Sig;
            Auxiliar->Sig->Ant = Auxiliar->Ant;
            free(Auxiliar);
        }
        else
            Actual = Actual->Sig;
    }
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    RegLD Ld;
    int k, Encontrado;          /* opción leída y resultado de la búsqueda */
    char c;                     /* letra encontrada o generada */
    InicializarListaConCabecera(&Ld);
    printf("valor de k");
    if (scanf("%d", &k) != 1)   /* AÑADIDO: fin de entrada */
        k = -1;
    srand((unsigned)time(NULL));            /* CAMBIO: randomize() */
    while (k >= 0)
    {
        switch (k)
        {
        case 0:
            RecorreHacialaIzquierda(Ld);
            break;
        case 1:
            RecorreHacialaDerecha(Ld);
            break;
        default:
            BuscaEnLista(Ld, k, &c, &Encontrado);
            if (!Encontrado)
            {
                c = 'A' + rand() % ('Z' - 'A' + 1);   /* CAMBIO: random(...) */
                InsertarEnListaOrdenada(Ld, c);
            }
            else if (Encontrado && (!EsUnaVocal(c)))
                BorrarConsonantes(Ld);
        }
        printf("\n");
        printf("valor dee k ");
        if (scanf("%d", &k) != 1)   /* AÑADIDO */
            k = -1;
    }
    return 0;
}
