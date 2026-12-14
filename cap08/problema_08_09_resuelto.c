/*
 * Problema 8.9 (resuelto) - Capítulo 8, "Problemas avanzados"
 * Páginas 190-192
 *
 * Enunciado:
 *   Implementar un programa con la siguiente estrategia de asignación de
 *   memoria en un TAD vector:
 *   - Operación de creación del vector se ha de reservar memoria para Mx(20)
 *     elementos.
 *   - Operación de asignación de un elemento con la que se van añadiendo
 *     consecutivamente los nuevos elementos en la memoria reservada y si no
 *     hubiera espacio se amplía a otros Mx elementos.
 *   - Operación de borrado de un elemento ha de ser de tal manera que un
 *     espacio equivalente al ocupado por el elemento quede libre para
 *     posteriores asignaciones.
 *
 * Análisis (libro): el vector tiene Comienzo (primer nodo de la lista con
 * la memoria reservada), Ultimo (último nodo usado) y n (nodos usados).
 * ReservaMemoria reserva Mx nodos enlazados. AsignarUnElemento pone el dato
 * en el siguiente de Ultimo (reservando otros Mx si no queda sitio) y no
 * comprueba repetidos. BorrarUnElemento busca el nodo (EncuentraDireccion)
 * y su anterior (BuscaAnterior), lo desengancha y lo coloca a continuación
 * de Ultimo para reutilizarlo.
 *
 * Correcciones:
 *   - "*V).Ultimo = (*V).Comienzo;" le falta el paréntesis de apertura (no
 *     compila).
 * OBSERVACIÓN: EncuentraDireccion recorre también los nodos reservados que
 *   aún no se han usado, cuyo campo el no tiene valor (malloc no lo
 *   inicializa): podría "encontrar" un valor basura. Se conserva.
 * OBSERVACIÓN: si se borra el único elemento (Comienzo == Ultimo),
 *   BuscaAnterior devuelve el mismo nodo, Ultimo no cambia y queda n = 0 con
 *   Ultimo distinto de NULL; la siguiente asignación deja el dato viejo como
 *   primer elemento. Se conserva; el main no lo hace.
 * AÑADIDO: main de prueba (el libro no lo da).
 */
#include <stdio.h>
#include <stdlib.h>
#define Mx 20                 /* nodos que se reservan cada vez */

typedef int Telemento;
struct lista
{
    Telemento el;             /* dato */
    struct lista *Sgte;       /* siguiente nodo */
};
typedef struct lista Lista;
typedef struct
{
    Lista *Comienzo, *Ultimo; /* primer nodo reservado y último usado */
    int n;                    /* nodos usados */
} Tvector;

/* Reserva Mx nodos enlazados y devuelve el primero */
Lista *ReservaMemoria(void)
{
    Lista *Puntero1, *Puntero2;   /* último nodo creado y primero de la tanda */
    int i;
    Puntero2 = (Lista *)malloc(sizeof(Lista));
    Puntero1 = Puntero2;
    for (i = 2; i <= Mx; i++)
    {
        Puntero1->Sgte = (Lista *)malloc(sizeof(Lista));
        Puntero1 = Puntero1->Sgte;
    }
    Puntero1->Sgte = NULL;
    return Puntero2;
}

void CreacionDelVector(Tvector *V)
{
    (*V).Comienzo = ReservaMemoria();
    (*V).Ultimo = NULL;
    (*V).n = 0;
}

void AsignarUnElemento(Tvector *V, Telemento T)
{
    if ((*V).Ultimo == NULL)                 /* vector vacío */
    {
        (*V).Comienzo->el = T;
        (*V).Ultimo = (*V).Comienzo;         /* CORRECCIÓN: faltaba "(" */
    }
    else
    {
        if ((((*V).n % Mx) == 0) && ((*V).Ultimo->Sgte == NULL))
            (*V).Ultimo->Sgte = ReservaMemoria();   /* sin sitio: otros Mx */
        (*V).Ultimo = (*V).Ultimo->Sgte;
        (*V).Ultimo->el = T;
    }
    (*V).n++;
}

Lista *EncuentraDireccion(Tvector V, Telemento el)
{
    Lista *Puntero1;   /* recorre la lista */
    int Encontrado;
    Encontrado = 0;
    Puntero1 = V.Comienzo;
    while (!Encontrado && Puntero1 != NULL)
    {
        Encontrado = Puntero1->el == el;
        if (!Encontrado)
            Puntero1 = Puntero1->Sgte;
    }
    return Puntero1;
}

Lista *BuscaAnterior(Tvector V, Lista *Puntero1)
{   /* Se supone que Puntero1 siempre está en V */
    Lista *Anterior;
    Anterior = V.Comienzo;
    if (Anterior != Puntero1)
        while (Anterior->Sgte != Puntero1)
            Anterior = Anterior->Sgte;
    return Anterior;
}

void BorrarUnElemento(Tvector *V, Telemento T)
{
    Lista *Puntero1, *Anterior, *Aux;   /* nodo a borrar, su anterior y el siguiente de Ultimo */
    Puntero1 = EncuentraDireccion(*V, T);
    if (Puntero1 != NULL)
    {
        Anterior = BuscaAnterior(*V, Puntero1);
        if (Puntero1 == (*V).Ultimo)     /* era el último usado: basta retroceder */
            (*V).Ultimo = Anterior;
        else
        {
            if ((*V).Comienzo == Puntero1)
                (*V).Comienzo = (*V).Comienzo->Sgte;
            else
                Anterior->Sgte = Puntero1->Sgte;
            /* enlaza a partir de V.Ultimo el nodo a borrar Puntero1 */
            Aux = (*V).Ultimo->Sgte;
            (*V).Ultimo->Sgte = Puntero1;
            Puntero1->Sgte = Aux;
        }
        (*V).n--;
    }
}

/* AÑADIDO: escribe los n elementos usados y cuántos nodos hay reservados */
void Mostrar(Tvector V)
{
    Lista *p = V.Comienzo;
    int i, total = 0;
    for (i = 0; i < V.n; i++, p = p->Sgte)
        printf("%d ", p->el);
    for (p = V.Comienzo; p != NULL; p = p->Sgte)
        total++;
    printf("(n = %d, nodos reservados = %d)\n", V.n, total);
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Tvector V;
    int i;
    CreacionDelVector(&V);
    for (i = 1; i <= 25; i++)       /* pasa de 20: reserva otros 20 */
        AsignarUnElemento(&V, i);
    Mostrar(V);
    BorrarUnElemento(&V, 1);        /* el primero */
    BorrarUnElemento(&V, 10);       /* uno intermedio */
    BorrarUnElemento(&V, 25);       /* el último */
    Mostrar(V);
    AsignarUnElemento(&V, 100);     /* reutiliza un hueco liberado */
    Mostrar(V);
    return 0;
}
