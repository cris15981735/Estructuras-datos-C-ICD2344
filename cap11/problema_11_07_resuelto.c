/*
 * Problema 11.7 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 257-258
 *
 * Enunciado:
 *   Implementar una Bicola en un array circular que pueda almacenar un
 *   máximo de 99 elementos.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 258),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * OBSERVACIÓN: el análisis del libro describe AnadeBiF con el movimiento de
 *   AnadeBiP ("pone en frente el anterior a frente"); aquí AnadeBiF avanza
 *   final, que es lo que pide la operación.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se define en primer lugar una constante MAXIMO que tendrá el valor máximo de elementos (100-1) que podrá contener la
 * bicola. Se define la bicola como una estructura cuyos campos (miembros) serán las variables enteras frente que apuntará
 * al primer elemento de la bicola y final que apuntará al último elemento de la bicola. Los datos de la bicola se almacenará
 *
 * en el miembro de la estructura A definido como un array de elementos. A continuación se implementan las operaciones defi-
 * nidas en el problema 11.4. Además, se usan las funciones siguientes:
 *
 * • ant. Es una función auxiliar que permite poner en círculo los miembros del array, haciendo que el siguiente de la posición
 *   MÁXIMO-1 sea la posición 0, pero retrocediendo hacia atrás.
 * • AnadeBiF . Añade un elemento a la bicola por el final. Para hacerlo comprobar que la bicola no esté llena, y en caso
 *   afirmativo, pone en frente el anterior a frente, para posteriormente poner en el array A en la posición final el ele-
 *   mento.
 * • PrimeroBiF. Comprueba que la bicola no esté vacía, y en caso de que así sea retorna el elemento del array A almacenado
 *   en la posición apuntada por el final.
 * • BorrarBiF . Elimina el último elemento que entró en la bicola. Primeramente comprueba que la bicola no esté vacía en
 *   cuyo caso, pone en final el anterior de final.
 *
 * Codificación (En la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

/* Misma representación que la cola del 11.1: array circular de MAXIMO
   posiciones con una siempre libre, así que caben 99 elementos. */
#define MAXIMO 100
typedef int TipoElemento;

typedef struct
{
    int frente;                /* posición del primer elemento */
    int final;                 /* posición del último elemento */
    TipoElemento A[MAXIMO];
} Bicola;

int sig(int i)                 /* avanza en círculo: después de MAXIMO-1, 0 */
{
    return (i + 1) % MAXIMO;
}

int ant(int i)                 /* retrocede en círculo: antes de 0, MAXIMO-1 */
{
    return (i + MAXIMO - 1) % MAXIMO;
}

void VaciaBi(Bicola *B)
{
    B->frente = 0;
    B->final = MAXIMO - 1;
}

int EsVaciaBi(Bicola B)
{
    return sig(B.final) == B.frente;
}

int EstallenaBi(Bicola B)
{
    return sig(sig(B.final)) == B.frente;
}

void AnadeBiP(Bicola *B, TipoElemento e)   /* por el principio */
{
    if (EstallenaBi(*B))
    {
        puts("Bicola llena");
        exit(1);
    }
    B->frente = ant(B->frente);  /* el frente retrocede una posición */
    B->A[B->frente] = e;
}

void AnadeBiF(Bicola *B, TipoElemento e)   /* por el final */
{
    if (EstallenaBi(*B))
    {
        puts("Bicola llena");
        exit(1);
    }
    B->final = sig(B->final);
    B->A[B->final] = e;
}

TipoElemento PrimeroBiP(Bicola B)
{
    if (EsVaciaBi(B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    return B.A[B.frente];
}

TipoElemento PrimeroBiF(Bicola B)
{
    if (EsVaciaBi(B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    return B.A[B.final];
}

void BorraBiP(Bicola *B)
{
    if (EsVaciaBi(*B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    B->frente = sig(B->frente);
}

void BorraBiF(Bicola *B)
{
    if (EsVaciaBi(*B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    B->final = ant(B->final);    /* el final retrocede una posición */
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Bicola B;
    int i, n = 0;              /* n: elementos añadidos hasta llenarla */
    VaciaBi(&B);
    for (i = 1; i <= 3; i++)
    {
        AnadeBiP(&B, -i);      /* quedan -3 -2 -1 1 2 3 */
        AnadeBiF(&B, i);
    }
    printf("Por el principio:");
    while (!EsVaciaBi(B))
    {
        printf(" %d", PrimeroBiP(B));
        BorraBiP(&B);
    }
    for (i = 1; i <= 3; i++)
    {
        AnadeBiP(&B, -i);
        AnadeBiF(&B, i);
    }
    printf("\nPor el final:    ");
    while (!EsVaciaBi(B))
    {
        printf(" %d", PrimeroBiF(B));
        BorraBiF(&B);
    }
    while (!EstallenaBi(B))    /* alternando extremos */
        if (n++ % 2)
            AnadeBiP(&B, n);
        else
            AnadeBiF(&B, n);
    printf("\nCaben %d elementos.\n", n);
    return 0;
}
