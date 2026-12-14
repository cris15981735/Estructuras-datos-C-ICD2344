/*
 * Problema 7.12 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 164-166
 *
 * Enunciado:
 *   Implementar el TAD conjunto capaz de almacenar 512 valores de tipo
 *   entero.
 *
 * Análisis (libro): un registro con el número de elementos y un array con
 * los elementos ordenados crecientemente. Errorconjunto se pone a 1 cuando
 * hay algún error (conjunto lleno). Buscar usa búsqueda binaria y devuelve
 * si está y la posición donde está o donde debería insertarse.
 *
 * Correcciones:
 *   - Buscar hacía "encontrado = 0;" (pone a NULL el puntero) y luego
 *     "*encontrado = 1" y "!encontrado": se cambia a *encontrado en los
 *     tres sitios. Con el código del libro el programa se cae.
 *   - Se quita el ';' tras la llave de cierre de Buscar (-pedantic).
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>

typedef struct
{
    int Numelementos;   /* cuántos elementos hay ahora en el conjunto */
    int L[512];         /* elementos ordenados crecientemente; empieza en 0 */
} Conjunto;

int Errorconjunto;      /* 1 si una operación falló (conjunto lleno) */

void ConjuntoVacio(Conjunto *c);
void Anade(Conjunto *c, int n);
int EsVacio(Conjunto c);
int Pertenece(Conjunto c, int n);
void Borra(Conjunto *c, int n);
int Cardinal(Conjunto c);
void Buscar(Conjunto c, int n, int *encontrado, int *p);

void ConjuntoVacio(Conjunto *c)
{
    Errorconjunto = 0;
    c->Numelementos = 0;
}

/* Búsqueda binaria de n. Si está, *p es su posición; si no, *p es la
   posición donde habría que insertarlo para mantener el orden. */
void Buscar(Conjunto c, int n, int *encontrado, int *p)
{
    int primero, ultimo, central;   /* límites y centro del tramo buscado */
    primero = 0;
    ultimo = c.Numelementos - 1;
    *encontrado = 0;                /* CORRECCIÓN: el libro pone encontrado = 0 */
    while ((primero <= ultimo) && (!*encontrado))
    {
        central = (primero + ultimo) / 2;
        if (c.L[central] == n)
            *encontrado = 1;
        else if (c.L[central] < n)
            primero = central + 1;
        else
            ultimo = central - 1;
    }
    if (!*encontrado)
        *p = primero;
    else
        *p = central;
}

void Anade(Conjunto *c, int n)
{
    int encontrado, p, i;   /* resultado de Buscar e índice de desplazamiento */
    Buscar(*c, n, &encontrado, &p);
    if (!encontrado)        /* sin repetidos: solo se añade si no está */
    {
        if (c->Numelementos < 512)
        {
            for (i = c->Numelementos - 1; i >= p; i--)
                c->L[i + 1] = c->L[i];   /* desplaza datos a la derecha */
            c->L[p] = n;
            c->Numelementos++;
        }
        else
            Errorconjunto = 1;
    }
}

int EsVacio(Conjunto c)
{
    return (c.Numelementos == 0);
}

int Cardinal(Conjunto c)
{
    return (c.Numelementos);
}

int Pertenece(Conjunto c, int n)
{
    int encontrado, p;
    Buscar(c, n, &encontrado, &p);
    return (encontrado);
}

void Borra(Conjunto *c, int n)
{
    int encontrado, p, i;
    Buscar(*c, n, &encontrado, &p);
    if (encontrado)
    {
        for (i = p; i < c->Numelementos - 1; i++)
            c->L[i] = c->L[i + 1];   /* desplaza datos hacia la izquierda */
        c->Numelementos--;
    }
}

/* AÑADIDO: muestra el conjunto entre llaves */
static void Mostrar(Conjunto c)
{
    int i;
    printf("{");
    for (i = 0; i < c.Numelementos; i++)
        printf(i ? ", %d" : "%d", c.L[i]);
    printf("}  cardinal %d\n", Cardinal(c));
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Conjunto c;   /* conjunto de prueba */
    int i;
    ConjuntoVacio(&c);
    printf("vacío: %d\n", EsVacio(c));
    Anade(&c, 7); Anade(&c, 3); Anade(&c, 9); Anade(&c, 3); Anade(&c, 1);
    Mostrar(c);                                    /* {1, 3, 7, 9} */
    printf("pertenece 7: %d, pertenece 5: %d\n", Pertenece(c, 7), Pertenece(c, 5));
    Borra(&c, 3); Borra(&c, 100);
    Mostrar(c);                                    /* {1, 7, 9} */
    for (i = 0; i < 600; i++)                      /* llenar hasta pasar de 512 */
        Anade(&c, i);
    printf("cardinal %d, Errorconjunto %d\n", Cardinal(c), Errorconjunto);
    return 0;
}
