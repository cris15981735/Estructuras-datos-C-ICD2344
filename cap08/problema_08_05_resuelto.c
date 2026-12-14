/*
 * Problema 8.5 (resuelto) - Capítulo 8, "Problemas básicos"
 * Páginas 182-183
 *
 * Enunciado:
 *   Escribir una función que decida si una cadena de caracteres es
 *   subcadena de otra cadena. Ambas cadenas vienen dadas por listas
 *   enlazadas de caracteres.
 *
 * Análisis (libro): para cada carácter de Cadena (primer while) se mira si
 * todos los caracteres de Subcadena están en posiciones consecutivas a
 * partir de él (segundo while).
 *
 * Correcciones:
 *   - "Lista *Sig;" dentro de struct Lista es C++: en C hay que escribir
 *     struct Lista. Se añade "typedef struct Lista Lista;".
 *   - Si el comienzo coincide pero Cadena se acaba antes que Subcadena
 *     (p. ej. Cadena "ab", Subcadena "bc"), Coincide queda a 1, Encontrado
 *     a 0 y Cadena no avanza: bucle infinito. Se avanza Cadena también en
 *     ese caso.
 * AÑADIDO: main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Lista Lista;   /* CORRECCIÓN: permite escribir Lista sin struct */
struct Lista
{
    char ch;         /* carácter del nodo */
    Lista *Sig;      /* siguiente carácter */
};

int EsSubcadenaDeCadena(Lista *Subcadena, Lista *Cadena)
{
    Lista *Puntero1, *Puntero2;   /* avanzan a la vez por Cadena y Subcadena */
    int Encontrado, Coincide;     /* subcadena hallada / tramo actual coincide */
    if (Cadena == NULL)
        return (Subcadena == NULL);
    else if (Subcadena == NULL)
        return 1;                 /* la cadena vacía es subcadena de todas */
    else
    {
        Encontrado = 0;
        while ((Cadena != NULL) && (!Encontrado))
        {
            if (Cadena->ch != Subcadena->ch)
                Cadena = Cadena->Sig;
            else                  /* Intento de búsqueda de coincidencia */
            {
                Puntero1 = Cadena->Sig;
                Puntero2 = Subcadena->Sig;
                Coincide = 1;
                while ((Puntero1 != NULL) && (Puntero2 != NULL) && Coincide)
                    if (Puntero1->ch == Puntero2->ch)
                    {
                        Puntero1 = Puntero1->Sig;
                        Puntero2 = Puntero2->Sig;
                    }
                    else
                        Coincide = 0;
                if (!Coincide)
                    Cadena = Cadena->Sig;   /* vuelve a avanzar en cadena */
                else
                {
                    Encontrado = Puntero2 == NULL;
                    if (!Encontrado)        /* CORRECCIÓN: sin esto, bucle infinito */
                        Cadena = Cadena->Sig;
                }
            }
        }
        return Encontrado;
    }
}

/* AÑADIDO: convierte un texto en lista de caracteres */
static Lista *Crear(const char *s)
{
    Lista *L = NULL, **fin = &L;   /* fin: dónde se engancha el siguiente */
    for (; *s; s++)
    {
        *fin = (Lista *)malloc(sizeof(Lista));
        (*fin)->ch = *s;
        (*fin)->Sig = NULL;
        fin = &(*fin)->Sig;
    }
    return L;
}

/* AÑADIDO: main de prueba */
int main(void)
{
    const char *pruebas[][2] = {{"estructuras", "truc"}, {"estructuras", "ras"},
                                {"estructuras", "rax"}, {"ab", "bc"},
                                {"aab", "ab"}, {"abc", ""}, {"", "a"}};
    int i;
    for (i = 0; i < 7; i++)
        printf("\"%s\" en \"%s\": %d\n", pruebas[i][1], pruebas[i][0],
               EsSubcadenaDeCadena(Crear(pruebas[i][1]), Crear(pruebas[i][0])));
    return 0;
}
