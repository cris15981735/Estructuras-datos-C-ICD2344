/*
 * Problema 7.13 (resuelto) - Capítulo 7, "Problemas avanzados"
 * Páginas 166-170
 *
 * Enunciado:
 *   Añadir al TAD Conjunto del ejercicio anterior las funciones incluido,
 *   unión, diferencia, diferenciasimétrica, e igualdad de conjuntos.
 *
 * Análisis (libro):
 *   - Unión: mezcla ordenada de los dos arrays, controlando que no se pase
 *     de 512 elementos.
 *   - Intersección: mezcla de las dos listas ordenadas quedándose con los
 *     elementos comunes.
 *   - Diferencia: recorre c1 y se queda con lo que no está en c2.
 *   - DiferenciaSimetrica, Igual e Incluido: con propiedades de conjuntos
 *     (A xor B = (A u B) - (A n B); A = B si (A-B) u (B-A) es vacío;
 *     A incluido en B si A-B es vacío).
 *
 * Correcciones:
 *   - Union: si c1 y c2 son vacíos, c3->Numelementos nunca se asignaba
 *     (valor indeterminado). Se inicializa a 0.
 *   - Union: en el último bucle el libro pone "c3->Numelementos = k;" y
 *     pierde el último elemento; los otros dos bucles usan k + 1, que es lo
 *     correcto (errata).
 *   - Union: se quita "int Enorconjunto = 0;", variable no usada (aviso).
 *   - Diferencia: "for (r1 = i; i < c1.Numelementos; r1++)" compara i en
 *     vez de r1: el bucle no termina y escribe fuera del array. Se cambia a
 *     r1 < c1.Numelementos.
 * OBSERVACIÓN: el prototipo del libro se llama Diferenciasimetrica y la
 *   definición DiferenciaSimetrica (en C son nombres distintos). Se deja un
 *   único nombre, DiferenciaSimetrica.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>

/* DEPENDENCIA: TAD Conjunto del problema 7.12 (con sus correcciones). */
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
/* FIN DEPENDENCIA */

void Union(Conjunto c1, Conjunto c2, Conjunto *c3);
void Interseccion(Conjunto c1, Conjunto c2, Conjunto *c3);
void Diferencia(Conjunto c1, Conjunto c2, Conjunto *c3);
void DiferenciaSimetrica(Conjunto c1, Conjunto c2, Conjunto *c3);
int Igual(Conjunto c1, Conjunto c2);
int Incluido(Conjunto c1, Conjunto c2);

void Union(Conjunto c1, Conjunto c2, Conjunto *c3)
{
    int i = 0, j = 0, k = -1;   /* i recorre c1, j recorre c2, k es la última posición escrita en c3 */
    c3->Numelementos = 0;       /* CORRECCIÓN: faltaba si ambos son vacíos */
    while ((i <= Cardinal(c1) - 1) && (j <= Cardinal(c2) - 1) && (!Errorconjunto))
    {
        k++;
        if (k > 511)
            Errorconjunto = 1;
        else
        {
            c3->Numelementos = k + 1;
            if (c1.L[i] < c2.L[j])          /* copia el menor de los dos */
            {
                c3->L[k] = c1.L[i];
                i++;
            }
            else if (c1.L[i] > c2.L[j])
            {
                c3->L[k] = c2.L[j];
                j++;
            }
            else if (c1.L[i] == c2.L[j])    /* común: se copia una sola vez */
            {
                c3->L[k] = c2.L[j];
                j++;
                i++;
            }
        }
    }
    while ((i <= Cardinal(c1) - 1) && (!Errorconjunto))   /* resto de c1 */
    {
        k++;
        if (k > 511)
            Errorconjunto = 1;
        else
        {
            c3->Numelementos = k + 1;
            c3->L[k] = c1.L[i];
            i++;
        }
    }
    while ((j <= Cardinal(c2) - 1) && (!Errorconjunto))   /* resto de c2 */
    {
        k++;
        if (k > 511)
            Errorconjunto = 1;
        else
        {
            c3->Numelementos = k + 1;   /* CORRECCIÓN: el libro pone k */
            c3->L[k] = c2.L[j];
            j++;
        }
    }
}

void Interseccion(Conjunto c1, Conjunto c2, Conjunto *c3)
{
    int i = 0, j = 0;
    c3->Numelementos = 0;
    while ((i <= Cardinal(c1) - 1) && (j <= Cardinal(c2) - 1))
        if (c1.L[i] < c2.L[j])
            i++;
        else if (c1.L[i] > c2.L[j])
            j++;
        else if (c1.L[i] == c2.L[j])   /* común: va a la intersección */
        {
            c3->Numelementos++;
            c3->L[c3->Numelementos - 1] = c2.L[j];
            j++;
            i++;
        }
}

void Diferencia(Conjunto c1, Conjunto c2, Conjunto *c3)
{
    int i = 0, j = 0, r1;   /* r1 recorre lo que queda de c1 al final */
    c3->Numelementos = 0;
    while ((i <= Cardinal(c1) - 1) && (j <= Cardinal(c2) - 1))
        if (c1.L[i] < c2.L[j])         /* está en c1 y no en c2 */
        {
            c3->Numelementos++;
            c3->L[c3->Numelementos - 1] = c1.L[i];
            i++;
        }
        else if (c1.L[i] > c2.L[j])
            j++;
        else if (c1.L[i] == c2.L[j])   /* común: no va */
        {
            j++;
            i++;
        }
    for (r1 = i; r1 < c1.Numelementos; r1++)   /* CORRECCIÓN: el libro compara i */
    {
        c3->L[c3->Numelementos] = c1.L[r1];
        c3->Numelementos++;
    }
}

void DiferenciaSimetrica(Conjunto c1, Conjunto c2, Conjunto *c3)
{
    Conjunto cu, ci;   /* unión e intersección de c1 y c2 */
    Union(c1, c2, &cu);
    Interseccion(c1, c2, &ci);
    Diferencia(cu, ci, c3);
}

int Incluido(Conjunto c1, Conjunto c2)
{
    Conjunto cd;   /* c1 - c2 */
    Diferencia(c1, c2, &cd);
    return (EsVacio(cd));
}

int Igual(Conjunto c1, Conjunto c2)
{
    Conjunto cd1, cd2, cu;   /* c1 - c2, c2 - c1 y su unión */
    Diferencia(c1, c2, &cd1);
    Diferencia(c2, c1, &cd2);
    Union(cd1, cd2, &cu);
    return (EsVacio(cu));
}

/* AÑADIDO: muestra el conjunto entre llaves */
static void Mostrar(const char *nombre, Conjunto c)
{
    int i;
    printf("%s = {", nombre);
    for (i = 0; i < c.Numelementos; i++)
        printf(i ? ", %d" : "%d", c.L[i]);
    printf("}\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Conjunto a, b, r;   /* dos conjuntos de prueba y el resultado */
    ConjuntoVacio(&a);
    ConjuntoVacio(&b);
    Anade(&a, 1); Anade(&a, 3); Anade(&a, 5); Anade(&a, 7);
    Anade(&b, 3); Anade(&b, 4); Anade(&b, 7); Anade(&b, 9);
    Mostrar("A", a);
    Mostrar("B", b);
    Union(a, b, &r);               Mostrar("A u B", r);
    Interseccion(a, b, &r);        Mostrar("A n B", r);
    Diferencia(a, b, &r);          Mostrar("A - B", r);
    DiferenciaSimetrica(a, b, &r); Mostrar("A xor B", r);
    printf("A incluido en B: %d\n", Incluido(a, b));
    Interseccion(a, b, &r);
    printf("(A n B) incluido en B: %d\n", Incluido(r, b));
    printf("A = B: %d, A = A: %d\n", Igual(a, b), Igual(a, a));
    return 0;
}
