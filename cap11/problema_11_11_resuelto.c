/*
 * Problema 11.11 (resuelto) - Capítulo 11, "Problemas básicos"
 * Página 265
 *
 * Enunciado:
 *   Escribir un programa que rellene aleatoriamente de datos enteros un
 *   vector y, mediante la estructura de montón mínimo ordene el vector
 *   crecientemente y lo presente en pantalla.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 265),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Usando la declaración y primitivas de gestión de un montón mínimo realizadas en el problema 11.10, se declara una cons-
 * tante Max2 para declarar un vector de enteros. Se define las funciones Rellena que genera aleatoriamente el vector de ente-
 * ros y la función Escribe que presenta el vector de enteros en pantalla. Por último, el programa principal se encarga de llamar
 * a las funciones para generar aleatorimente el vector, cargarlo en el montículo y posteriormente volver a poner el montículo
 * en el vector para dejarlo ordenado.
 *
 * Codificación (solución en página web del libro).
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* DEPENDENCIA: montón mínimo del problema 11.10 (copiado sin cambios) */

#define MAXIMO 100
typedef int Telemento;
typedef struct
{
    Telemento a[MAXIMO + 1];   /* posiciones 1..MAXIMO */
    int n;                     /* elementos guardados */
} Monticulo;

void Subir(Monticulo *monticulo, int pos)
{
    Telemento Clave;           /* dato que sube */
    int padre, EsMonton = 0;   /* posición del padre; 1 cuando ya está en su sitio */
    Clave = monticulo->a[pos]; /* guarda el dato */
    padre = pos / 2;
    while ((padre >= 1) && !EsMonton)
        if (monticulo->a[padre] > Clave)
        {
            monticulo->a[pos] = monticulo->a[padre];   /* baja al hueco el padre */
            pos = padre;
            padre = padre / 2;                         /* sube un nivel en el árbol */
        }
        else
            EsMonton = 1;
    monticulo->a[pos] = Clave;                         /* sitúa la clave en su posición */
}

void Insertar(Monticulo *monticulo, Telemento Clave)
{
    if (monticulo->n == MAXIMO)
        puts("No es posible insertar nuevas claves: montículo lleno");
    else
    {
        (monticulo->n)++;
        monticulo->a[monticulo->n] = Clave;
        Subir(monticulo, monticulo->n);
    }
}

void CrearMonticulo(Monticulo *monticulo)
{
    monticulo->n = 0;
}

int EsVacio(Monticulo monticulo)
{
    return monticulo.n == 0;
}

Telemento BuscarMinimo(Monticulo monticulo)
{
    if (monticulo.n == 0)
        puts("monticulo vacio");
    return monticulo.a[1];
}

void Criba(int a[], int primero, int ultimo)
{
    /* primero: indice del nodo raiz */
    int EsMonticulo = 0, HijoMenor, aux;   /* fin; hijo con menor clave; temporal */
    while ((2 * primero <= ultimo) && !EsMonticulo)
    {   /* primera condición expresa que no sea un nodo hoja */
        if (2 * primero == ultimo)         /* tiene un único descendiente */
            HijoMenor = 2 * primero;
        else if (a[2 * primero] < a[2 * primero + 1])
            HijoMenor = 2 * primero;
        else
            HijoMenor = 2 * primero + 1;
        /* compara raiz con el menor de los hijos */
        if (a[HijoMenor] < a[primero])
        {
            aux = a[primero];
            a[primero] = a[HijoMenor];
            a[HijoMenor] = aux;
            primero = HijoMenor;           /* continua por la rama de claves mínimas */
        }
        else
            EsMonticulo = 1;
    }
}

void EliminarMinimo(Monticulo *monticulo)
{
    if (EsVacio(*monticulo))
    {
        puts("No es posible elminar clave: montículo vacio");
        exit(1);
    }
    else
    {
        monticulo->a[1] = monticulo->a[monticulo->n];
        monticulo->n = monticulo->n - 1;
        Criba(monticulo->a, 1, monticulo->n);
    }
}
/* FIN DEPENDENCIA */

#define Max2 20                /* tamaño del vector que se ordena */

/* Rellena el vector con enteros aleatorios entre 0 y 99 */
void Rellena(int v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        v[i] = rand() % 100;
}

void Escribe(const int v[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", v[i]);
    printf("\n");
}

int main(void)
{
    int v[Max2];
    int i;
    Monticulo m;               /* montón mínimo: la raíz es el menor */
    srand((unsigned)time(NULL));
    Rellena(v, Max2);
    printf("Vector inicial: ");
    Escribe(v, Max2);
    CrearMonticulo(&m);
    for (i = 0; i < Max2; i++) /* se carga el vector en el montón */
        Insertar(&m, v[i]);
    /* se saca siempre el mínimo: salen en orden creciente */
    for (i = 0; i < Max2; i++)
    {
        v[i] = BuscarMinimo(m);
        EliminarMinimo(&m);
    }
    printf("Vector ordenado: ");
    Escribe(v, Max2);
    return 0;
}
