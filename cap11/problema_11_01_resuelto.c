/*
 * Problema 11.1 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 249-250
 *
 * Enunciado:
 *   Implementar una cola en un array circular que pueda almacenar un máximo
 *   de 99 elementos.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 250),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se define en primer lugar una constante MAXIMO que tendrá el valor máximo de elementos (100-1) que podrá contener la
 * cola. Se define la cola como una estructura cuyos campos (miembros) serán las variables enteras frente que apuntará al pri-
 * mer elemento de la cola y final que apuntará al último elemento de la cola. Los datos de la cola se almacenarán en el miem-
 * bro de la estructura A definido como un array de elementos. Posteriormente se implementa las primitivas que son: VaciaC,
 * EsvaciaC, AnadeC, BorraC, PrimeroC. Además se implementan la función EstallenaC, de la siguiente forma:
 *
 * • VaciaC. Crea la cola vacía poniendo frente a 0 y final MAXIMO -1.
 * • sig. Es una función auxiliar que permite poner en círculo los miembros del array, haciendo que el siguiente de la posición
 *    MAXIMO-1 sea la posición 0.
 *
 * • EsvaciaC. Indica cuándo estará la cola vacía. Ocurre cuando el siguiente de final coincide con frente.
 * • EstallenaC. Si bien no es una primitiva básica de gestión de una cola al realizar la implementación con un array, hay
 *   que tenerla para prevenir posibles errores. Cada vez que se añade a la cola se llama a la función EstallenaC que decide
 *   si la cola está llena. Ocurre si el siguiente del siguiente de final coincide con frente.
 * • AnadeC . Añade un elemento a la cola. Para hacerlo comprueba que la cola no esté llena, y en caso afirmativo, pone en
 *   final el siguiente de final, para posteriormente poner en esa posición el elemento.
 * • PrimeroP. Comprueba que la cola no esté vacía, y en caso de que así sea retorna el elemento del array A almacenado en
 *   la posición apuntada por el frente.
 * • BorrarP . Elimina el primer elemento que entró en la cola. Primeramente comprueba que la cola no esté vacía en cuyo
 *   caso, pone en frente el siguiente de frente.
 *
 * Codificación (se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

/* Array circular de MAXIMO posiciones. Una queda siempre libre para
   distinguir la cola vacía (sig(final) == frente) de la llena
   (sig(sig(final)) == frente); por eso caben MAXIMO - 1 = 99 elementos. */
#define MAXIMO 100
typedef int TipoElemento;

typedef struct
{
    int frente;                /* posición del primer elemento */
    int final;                 /* posición del último elemento */
    TipoElemento A[MAXIMO];
} Cola;

int sig(int i)                 /* el siguiente de MAXIMO-1 es 0 */
{
    return (i + 1) % MAXIMO;
}

void VaciaC(Cola *C)
{
    C->frente = 0;
    C->final = MAXIMO - 1;     /* así sig(final) == frente */
}

int EsvaciaC(Cola C)
{
    return sig(C.final) == C.frente;
}

int EstallenaC(Cola C)
{
    return sig(sig(C.final)) == C.frente;
}

void AnadeC(Cola *C, TipoElemento e)
{
    if (EstallenaC(*C))
    {
        puts("Cola llena");
        exit(1);
    }
    C->final = sig(C->final);
    C->A[C->final] = e;
}

TipoElemento PrimeroC(Cola C)
{
    if (EsvaciaC(C))
    {
        puts("Cola vacía");
        exit(1);
    }
    return C.A[C.frente];
}

void BorraC(Cola *C)
{
    if (EsvaciaC(*C))
    {
        puts("Cola vacía");
        exit(1);
    }
    C->frente = sig(C->frente);
}

/* AÑADIDO: main de prueba. Se llena la cola dos veces para que los índices
   den la vuelta al array. */
int main(void)
{
    Cola C;
    int i, vuelta, n;          /* n: elementos que se llegaron a añadir */
    VaciaC(&C);
    for (vuelta = 0; vuelta < 2; vuelta++)
    {
        n = 0;
        while (!EstallenaC(C))
            AnadeC(&C, n++);
        printf("Vuelta %d: caben %d elementos. Salen:", vuelta + 1, n);
        for (i = 0; !EsvaciaC(C); i++)
        {
            if (i < 3 || i >= n - 2)
                printf(" %d", PrimeroC(C));
            else if (i == 3)
                printf(" ...");
            BorraC(&C);
        }
        printf("\n");
    }
    return 0;
}
