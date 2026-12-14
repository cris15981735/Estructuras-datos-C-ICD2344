/*
 * Problema 8.8 (resuelto) - Capítulo 8, "Problemas avanzados"
 * Páginas 189-190
 *
 * Enunciado:
 *   Escriir una función que reciba como parámetro una lista enlazada de
 *   números enteros así como su longitud y nos devuelva la lista ordenada,
 *   moviendo sólamente punteros.
 *
 * Análisis (libro): método de la burbuja (intercambia datos contiguos)
 * moviendo los punteros en lugar de la información (ver burbuja, cap. 5).
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>   /* AÑADIDO: malloc para el main de prueba */

struct lista
{
    int x;                  /* dato */
    struct lista *Sig;      /* siguiente nodo */
};
typedef struct lista Lista;

void ordena(Lista **L, int n)
{
    int i, j;                           /* pasada y posición dentro de la pasada */
    Lista *Auxiliar, *Auxiliar1;        /* par de nodos contiguos que se comparan */
    Lista *Anterior;                    /* nodo anterior a Auxiliar (NULL si es el primero) */
    for (i = 1; i < n; i++)             /* n - 1 pasadas */
    {
        j = 1;
        Auxiliar = *L;
        Anterior = NULL;
        while (j <= (n - i))
        {
            Auxiliar1 = Auxiliar->Sig;
            if (Auxiliar->x > Auxiliar1->x)   /* desordenados: se intercambian los nodos */
            {
                Auxiliar->Sig = Auxiliar1->Sig;
                Auxiliar1->Sig = Auxiliar;
                if (Anterior == NULL)
                {
                    *L = Auxiliar1;
                    Anterior = *L;
                }
                else
                {
                    Anterior->Sig = Auxiliar1;
                    Anterior = Auxiliar1;
                }
                Auxiliar = Anterior->Sig;
            }
            else
            {
                Anterior = Auxiliar;
                Auxiliar = Auxiliar1;
            }
            j++;
        }
    }
}

/* AÑADIDO: main de prueba */
int main(void)
{
    int v[] = {7, 3, 9, 1, 3, 8, 2};   /* datos de prueba */
    int n = 7, i;
    Lista *L = NULL, *p;
    for (i = n - 1; i >= 0; i--)       /* crea la lista 7 3 9 1 3 8 2 */
    {
        p = (Lista *)malloc(sizeof(Lista));
        p->x = v[i];
        p->Sig = L;
        L = p;
    }
    ordena(&L, n);
    for (p = L; p != NULL; p = p->Sig)
        printf("%d ", p->x);
    printf("\n");
    return 0;
}
