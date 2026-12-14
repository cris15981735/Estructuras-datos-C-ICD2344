/*
 * Problema 3.2 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Página 40
 *
 * Enunciado:
 *   Escribir una función que decida si un vector es mayoritario. Un vector es
 *   mayoritario si existe un elemento almacenado en el vector tal que se repite
 *   más de la mitad de las veces.
 *
 * El libro solo da la función. Se añade un main de prueba (marcado AÑADIDO).
 *
 * OBSERVACIÓN: la condición del libro, ContM > (n+1)/2, falla con n impar.
 *   Ej.: n = 5 y un valor repetido 3 veces (más de la mitad) -> (5+1)/2 = 3 y
 *   3 > 3 es falso. La condición correcta sería ContM > n/2. Se conserva el
 *   código del libro; el main muestra el caso que falla.
 */
#include <stdio.h>

/* Devuelve 1 si algún valor aparece más de n/2 veces en A, 0 si no. */
int Mayoritario(int A[], int n)
{
    int i, j;   /* i: elemento candidato; j: recorre desde i hacia la derecha */
    int Cont;   /* repeticiones de A[i] desde la posición i */
    int ContM;  /* mayor número de repeticiones encontrado hasta ahora */
    int Yaes;   /* 1 cuando ya se sabe que el vector es mayoritario */

    Yaes = 0; ContM = 0;
    /* Se deja de buscar en cuanto se sabe que es mayoritario. */
    for (i = 0; (i < n) && (!Yaes); i++)
    {
        Cont = 0;
        /* Solo cuenta a la derecha: si contando a la izquierda ya fuera
           mayoritario, el bucle exterior habría terminado antes. */
        for (j = i; j < n; j++)
            if (A[i] == A[j])
                Cont++;
        if (ContM < Cont)
        {
            ContM = Cont;
            Yaes = ContM > (n + 1) / 2;   /* ver OBSERVACIÓN en la cabecera */
        }
    }
    return (Yaes);
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    int par[4]   = {7, 7, 7, 1};      /* 3 de 4: mayoritario */
    int impar[5] = {2, 2, 2, 9, 8};   /* 3 de 5: mayoritario, el libro dice que no */

    printf("{7,7,7,1}   -> %d (esperado 1)\n", Mayoritario(par, 4));
    printf("{2,2,2,9,8} -> %d (esperado 1)\n", Mayoritario(impar, 5));
    return 0;
}
