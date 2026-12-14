/*
 * Problema 9.6 (resuelto) - Capítulo 9, "Problemas avanzados"
 * Páginas 210-213
 *
 * Enunciado:
 *   Escribir un programa que lea una sucesión de números enteros de un
 *   archivo de texto y cree una lista doblemente encadenada. Posteriormente
 *   lea un número entero de la entrada, y si está en la lista hacer una
 *   reestructuración de la lista de tal forma que dicho elemento sea la
 *   cabecera de la lista y su predecesor el final.
 *
 * Análisis (libro): Crearlista lee los números (termina con 0) creando
 * primero los enlaces Ant y después los Sig; Frente y Final apuntan a los
 * extremos. buscar localiza el dato y, si está, une el Final antiguo con el
 * Frente antiguo y corta la lista delante del dato, que pasa a ser el
 * Frente (su anterior pasa a ser el Final). escribelista presenta la lista.
 *
 * Correcciones:
 *   - El archivo se abría con fopen("datos.dat", "wt"): modo escritura, que
 *     vacía el archivo y no permite leerlo (Numero queda sin valor). Para
 *     leer es "r" (la "t" de modo texto no es estándar y se quita).
 * CAMBIO: "void main" pasa a "int main".
 * AÑADIDO: si no se puede leer el dato de la entrada, el programa termina.
 * AÑADIDO: archivo de prueba datos.dat (en esta carpeta) con
 *   "12 5 33 8 21 7 0". Ejecutar el programa desde cap09/.
 * OBSERVACIÓN: si el archivo no termina en 0, fscanf falla en el fin de
 *   archivo, Numero no cambia y Crearlista no termina. Si la lista está
 *   vacía, escribelista(NULL) hace Auxiliar->Sig y se cae. Se conserva.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct listaD
{
    struct listaD *Ant, *Sig;  /* anterior y siguiente */
    int n;                     /* dato */
} ListaD;

/* Esta función crea la lista doble; devuelve el puntero Frente al primer
   nodo, y el puntero Final al último nodo de la lista */
void Crearlista(ListaD **Frente, ListaD **Final, FILE *f)
{
    int Numero;                /* número leído; 0 termina */
    ListaD *p;
    *Final = NULL;
    fscanf(f, "%d", &Numero);
    while (Numero != 0)
    {   /* lee y crea solo los punteros de la izquierda */
        p = (ListaD *)malloc(sizeof(ListaD));
        p->Ant = *Final;
        p->n = Numero;
        *Final = p;
        fscanf(f, "%d", &Numero);
    }
    *Frente = *Final;
    if (*Final != NULL)
    {
        (*Frente)->Sig = NULL;
        while ((*Frente)->Ant != NULL)
        {   /* crea los punteros de la derecha, retrocediendo hasta el primero */
            (*Frente)->Ant->Sig = *Frente;
            *Frente = (*Frente)->Ant;
        }
    }
}

/* Búsqueda en la lista de un nodo con el dato n. Si encuentra el nodo este
   será el Frente y su nodo anterior el Final.
   s = 0 hecho, s = 1 lista vacía, s = 2 no encontrado */
void buscar(ListaD **Frente, ListaD **Final, int n, int *s)
{
    ListaD *f1;                /* recorre la lista */
    int t;                     /* 1 mientras sigue la búsqueda */
    f1 = *Frente;
    if (f1 == NULL)
    {
        *s = 1;                /* s=1 la lista está vacía */
        printf(" la lista está vacía    error");
    }
    else
    {
        t = 1;
        while (t)
        {
            if (f1->n == n)
            {   /* reestructuración de la lista */
                (*Final)->Sig = *Frente;   /* unir Frente y Final antiguo */
                (*Frente)->Ant = *Final;
                *Frente = f1;              /* nuevo Frente */
                *Final = f1->Ant;          /* nuevo Final */
                (*Frente)->Ant = NULL;     /* anular los punteros antiguos */
                (*Final)->Sig = NULL;
                t = 0;
                *s = 0;
            }
            else
            {
                if (f1 == *Final)
                {
                    *s = 2;                /* s= 2 elemento no encontrado */
                    t = 0;
                }
                else
                    f1 = f1->Sig;
            }
        }
    }
}

void escribelista(ListaD *Auxiliar)
{
    printf("%10c", ' ');
    while (Auxiliar->Sig != NULL)
    {
        printf("%5d", Auxiliar->n);
        Auxiliar = Auxiliar->Sig;
    }
    printf("%5d\n", Auxiliar->n);
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    ListaD *Frente, *Final, *Auxiliar;
    int ni, s;                 /* dato leído y estado de buscar */
    FILE *f;
    if ((f = fopen("datos.dat", "r")) == NULL)   /* CORRECCIÓN: el libro pone "wt" */
    {
        printf(" error en archivo texto");
        exit(1);
    }
    Crearlista(&Frente, &Final, f);
    printf(" creada la lista cuyo orden es");
    Auxiliar = Frente;
    escribelista(Auxiliar);
    printf("\n dato");
    if (scanf("%d", &ni) != 1)   /* AÑADIDO: sin dato, termina */
        return 0;
    buscar(&Frente, &Final, ni, &s);
    if (s == 1)
        printf("la lista está vacía error");
    else
    {
        printf(" dado el valor %d la nueva lista es", ni);
        if (s == 2)
        {
            printf(" dato no encontrado\n");
            s = 0;
        }
        else
        {
            Auxiliar = Frente;
            escribelista(Auxiliar);
            printf("\n");
        }
    }
    printf("\n");
    fclose(f);
    return 0;
}
