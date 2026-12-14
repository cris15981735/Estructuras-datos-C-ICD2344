/*
 * Problema 4.7 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 71-74
 *
 * Enunciado:
 *   Escribir un programa que, dado un conjunto de objetos con un peso y un
 *   valor, encuentre la selección de los mismos cuya suma de valores sea la
 *   más alta posible, pero cuya suma de pesos no supere un peso límite dado.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main() -> int main(void); funciones sin parámetros con (void).
 * Correcciones (el código del libro no compila en C):
 *   - Usaba "Objeto" y "Conjunto" como tipos sin la palabra struct (eso es
 *     C++). Se escribe struct Objeto / struct Conjunto.
 *   - "Else" con mayúscula -> else.
 *   - Un comentario sin "//" (numero de objetos elegidos).
 * Datos de prueba del libro (función Leeautomatico, límite 40): objetos
 *   1, 2 y 4, valor óptimo 57.
 */
#include <stdio.h>

#define Maximo 14   /* número máximo de objetos */

struct Objeto
{
    int Peso, Valor;
};

/* Datos del problema: n objetos con su peso y valor. */
struct
{
    int n;                            /* número de objetos */
    struct Objeto Objetos[Maximo];    /* CORRECCIÓN: antes "Objeto Objetos" */
} a;

/* Una selección: k objetos elegidos, cuyos índices están en b[0..k-1]. */
struct Conjunto
{
    int k;            /* número de objetos elegidos */
    int b[Maximo];    /* índices de los objetos elegidos */
};

/* Selección en curso y mejor selección encontrada hasta ahora. */
struct Conjunto Seleccion, SeleccionOptima;   /* CORRECCIÓN: faltaba struct */

int LimiteDePeso;   /* la suma de pesos no puede superarlo */

void EnsayarObjeto(int i, int PesoAlcanzado, int ValorAlcanzable, int *MejorValor);
void LeerObjetos(void);
void Leeautomatico(void);
void EscribirOptimo(int mejor);

int main(void)   /* CAMBIO: antes void main() */
{
    int i;
    int MaxValor;     /* suma de todos los valores: cota inicial para podar */
    int MejorValor;   /* mejor valor encontrado (sale por puntero) */

    LeerObjetos();
    printf("Peso máximo = ");
    scanf("%d", &LimiteDePeso);
    for (MaxValor = i = 0; i < a.n; i++)
        MaxValor += a.Objetos[i].Valor;
    MejorValor = 0;
    Seleccion.k = SeleccionOptima.k = 0;
    /* objeto 0, peso acumulado 0, valor alcanzable = todos */
    EnsayarObjeto(0, 0, MaxValor, &MejorValor);
    EscribirOptimo(MejorValor);
    printf("\n");   /* AÑADIDO: salto de línea final */
    return 0;
}

void LeerObjetos(void)
{
    int j;
    do
    {
        printf("Número de objetos: ");
        scanf("%d", &a.n);
    } while ((a.n < 1) || (a.n > Maximo));
    for (j = 0; j < a.n; j++)
    {
        printf("\tObjeto %d , <peso,valor> = ", j + 1);
        scanf("%d %d", &a.Objetos[j].Peso, &a.Objetos[j].Valor);
    }
}

/* Esquema de mejor solución con poda. Para el objeto i hay dos ramas:
   - incluirlo, si su peso cabe bajo el límite;
   - excluirlo, si aun sin su valor se puede superar el mejor valor
     conocido (ValorAlcanzable es la cota de lo que aún se puede lograr). */
void EnsayarObjeto(int i, int PesoAlcanzado, int ValorAlcanzable, int *MejorValor)
{
    int ValorExclusion;   /* cota del valor si se excluye el objeto i */

    /* Rama 1: incluir el objeto i */
    if (PesoAlcanzado + a.Objetos[i].Peso <= LimiteDePeso)
    {
        Seleccion.b[Seleccion.k] = i;   /* añade índice */
        Seleccion.k++;
        if (i < a.n - 1)
            EnsayarObjeto(i + 1, PesoAlcanzado + a.Objetos[i].Peso,
                          ValorAlcanzable, MejorValor);
        else   /* CORRECCIÓN: antes "Else". Último objeto: es una solución */
            if (ValorAlcanzable > (*MejorValor))
            {
                /* mejor que la anterior: se guarda */
                SeleccionOptima = Seleccion;
                (*MejorValor) = ValorAlcanzable;
            }
        Seleccion.k--;   /* deshace la inclusión */
    }

    /* Rama 2: excluir el objeto i (el valor alcanzable baja) */
    ValorExclusion = ValorAlcanzable - a.Objetos[i].Valor;
    if (ValorExclusion > (*MejorValor))   /* si no, se poda */
    {
        if (i < a.n - 1)
            EnsayarObjeto(i + 1, PesoAlcanzado, ValorExclusion, MejorValor);
        else
        {
            SeleccionOptima = Seleccion;
            (*MejorValor) = ValorExclusion;
        }
    }
}

void EscribirOptimo(int Mejor)
{
    int j;
    printf("Selección de objetos que forma la selección óptima\n");
    for (j = 0; j < SeleccionOptima.k; j++)
        printf("Objeto %d = <%d,%d> \n", SeleccionOptima.b[j] + 1,
               a.Objetos[SeleccionOptima.b[j]].Peso,
               a.Objetos[SeleccionOptima.b[j]].Valor);
    printf(" Valor óptimo = %d \t para un peso máximo = %d", Mejor, LimiteDePeso);
}

/* Alternativa del libro a LeerObjetos con datos fijos (no se llama en main;
   los mismos datos se pueden dar por teclado). */
void Leeautomatico(void)
{
    a.n = 4;
    a.Objetos[0].Peso = 10; a.Objetos[0].Valor = 18;
    a.Objetos[1].Peso = 11; a.Objetos[1].Valor = 20;
    a.Objetos[2].Peso = 12; a.Objetos[2].Valor = 17;
    a.Objetos[3].Peso = 13; a.Objetos[3].Valor = 19;
}
