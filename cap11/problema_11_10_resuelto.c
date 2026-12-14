/*
 * Problema 11.10 (resuelto) - Capítulo 11, "Problemas básicos"
 * Páginas 263-265
 *
 * Enunciado:
 *   Codificar en C las primitivas de gestión de un montículo mínimo.
 *
 * Análisis (libro): el montículo es una estructura con n (número de
 * elementos) y un array a que usa las posiciones 1..MAXIMO (no la 0, para
 * que los hijos de i estén en 2*i y 2*i+1).
 *   - CrearMonticulo: n = 0.  EsVacio: n == 0.
 *   - BuscarMinimo: el mínimo está en a[1].
 *   - Insertar: pone la clave al final y la hace Subir mientras su padre
 *     sea mayor.
 *   - EliminarMinimo: pone el último en a[1], decrementa n y lo hunde con
 *     Criba hasta que se cumple la condición de montículo mínimo.
 * AÑADIDO: includes (stdio.h, stdlib.h) y main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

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

/* AÑADIDO: main de prueba: sacar sucesivamente el mínimo da los datos ordenados */
int main(void)
{
    Monticulo m;
    int datos[] = {42, 7, 19, 3, 25, 7, 88, 1, 60};
    int i;
    CrearMonticulo(&m);
    for (i = 0; i < 9; i++)
        Insertar(&m, datos[i]);
    while (!EsVacio(m))        /* 1 3 7 7 19 25 42 60 88 */
    {
        printf("%d ", BuscarMinimo(m));
        EliminarMinimo(&m);
    }
    printf("\n");
    return 0;
}
