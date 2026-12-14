/*
 * Problema 5.19 (resuelto) - Capítulo 5, "Algoritmos avanzados"
 * Página 118
 *
 * Enunciado:
 *   Dado un vector x de n (impar) elementos reales, diseñar una función que
 *   calcule y devuelva la mediana de este vector (valor tal que la mitad de
 *   los números son mayores o iguales y la otra mitad son menores o
 *   iguales).
 *
 * El libro solo da la función mediana, que llama al k-ésimo elemento
 * "resuelto en el Ejercicio 2.11". Se añade un main de prueba (AÑADIDO).
 * Correcciones:
 *   - "return (Kesimo(a,1,n,n/2+1);" le faltaba un paréntesis de cierre.
 * OBSERVACIÓN: el k-ésimo está en el problema 2.19 (pág. 28-29), no en el
 *   2.11, y allí se llama K_esimo.
 */
#include <stdio.h>

/* DEPENDENCIA: función K_esimo del problema 2.19 (capítulo 2, no incluido
   en este repositorio). El código del libro no compila ni es correcto:
   - "float K_esimo(...);" lleva un ';' antes de la llave.
   - Declara "int aux" pero usa "Aux", y el temporal debe ser float.
   - Tras la partición usa "if (k > i) Der = j;" y recurre con (Izq, j);
     el esquema que describe su análisis (partición de Hoare) es
     "if (k < i) Der = j;" y seguir con (Izq, Der).
   Se incluye con esas correcciones. Trabaja con índices Izq..Der del
   array, como la llamada de mediana (1..n). */
float Kesimo(float A[], int Izq, int Der, int k)
{
    int i, j;    /* índices que avanzan desde cada extremo */
    float x;     /* pivote (elemento central) */
    float Aux;   /* temporal para el intercambio */
    x = A[(Izq + Der) / 2];
    i = Izq;
    j = Der;
    do
    {
        while (A[i] < x)   /* A[i] es pequeño: avanzar */
            i++;
        while (A[j] > x)   /* A[j] es grande: retroceder */
            j--;
        if (i <= j)        /* no se han cruzado: intercambiar */
        {
            Aux = A[i];
            A[i] = A[j];
            A[j] = Aux;
            i++;
            j--;
        }
    } while (i <= j);
    /* pequeños a la izquierda (hasta j) y grandes a la derecha (desde i) */
    if (j < k)
        Izq = i;   /* buscar por la derecha */
    if (k < i)
        Der = j;   /* buscar por la izquierda */
    if (Izq < Der)
        return Kesimo(A, Izq, Der, k);   /* aún no está localizado */
    else
        return A[k];
}
/* FIN DEPENDENCIA */

/* Con n impar y datos en a[1..n], la mediana es el elemento que ocuparía
   la posición n/2 + 1 si el vector estuviera ordenado. */
float mediana(float a[], int n)
{
    return (Kesimo(a, 1, n, n / 2 + 1));   /* CORRECCIÓN: faltaba ')' */
}

/* AÑADIDO: main de prueba, no está en el libro. */
int main(void)
{
    float a[] = {0, 9, 2, 7, 4, 5, 1, 8};   /* a[0] no se usa: datos en a[1..7] */
    printf("mediana = %.0f (esperado 5)\n", mediana(a, 7));
    return 0;
}
