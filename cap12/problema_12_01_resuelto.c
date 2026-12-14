/*
 * Problema 12.1 (resuelto) - Capítulo 12, "Problemas básicos"
 * Páginas 275-278
 *
 * Enunciado:
 *   Implementar una tabla dispersa donde almacenar la siguiente información
 *   sobre una serie de productos: "código de producto"(tipo cadena),
 *   "proveedor"(cadena), "precio"(entero) y "cantidad"(entero). El número
 *   máximo de productos sobre los que se considera va a ser necesario
 *   guardar información es 100. Utilizar una función hash aritmética
 *   modular y el método de exploración lineal para la resolución de
 *   colisiones.
 *
 * Análisis (libro):
 *   - Crear: la tabla es un vector de 127 punteros a Producto (siempre
 *     habrá sitio), todos a NULL.
 *   - Insertar: si el producto no está, se calcula su dirección con la
 *     función hash; si está ocupada, se resuelve la colisión con prueba
 *     lineal: búsqueda secuencial del primer hueco, tratando la tabla como
 *     circular.
 *   - Consultas: buscar localiza la clave y salidaDatos muestra el registro.
 *   - Borrar: los borrados se quedan en la tabla; el campo esta indica si
 *     el producto está dado de alta (1) o de baja (0).
 *
 * Correcciones:
 *   - En buscar el libro escribe "t.tabla[p → cod_prod" (falta "]" y la
 *     flecha no es "->"): no compila. Es t.tabla[p]->cod_prod.
 * CAMBIO: en transforma, strlen se convierte a int (aviso de signo).
 * OBSERVACIÓN: en borrar, "numElementos--" y el cálculo del factor de
 *   carga quedan fuera del if (faltan llaves): se descuenta aunque la clave
 *   no esté. Además ese factor se calcula con división entera (siempre 0).
 *   Se conserva.
 * AÑADIDO: main de prueba.
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MaxReg 127             /* tamaño de la tabla (número primo) */

typedef struct
{
    char cod_prod[4], proveedor[31];   /* código (3 caracteres) y proveedor */
    int precio, cantidad;
    int esta;                  /* 1 dado de alta, 0 dado de baja */
} Producto;

typedef struct
{
    Producto *tabla[MaxReg];   /* NULL: nunca se ha usado la posición */
    int numElementos;
    double factorCarga;        /* numElementos / MaxReg */
} TablaDispersa;

void crear(TablaDispersa *t)
{
    int j;
    for (j = 0; j < MaxReg; j++)
        t->tabla[j] = NULL;
    t->numElementos = 0;
    t->factorCarga = 0.0;
}

/* Convierte la clave en un número: suma de los códigos de sus caracteres */
int transforma(const char *clave)
{
    int j;
    int d = 0;
    for (j = 0; j < (int)strlen(clave); j++)   /* CAMBIO: (int) */
    {
        d = d + clave[j];
    }
    return d;
}

/* Primera posición libre a partir de la dirección base (prueba lineal) */
int direccion(TablaDispersa t, const char *clave)
{
    int p;                     /* posición que se prueba */
    int d;
    d = transforma(clave);
    /* se aplica aritmética modular para obtener dirección base */
    p = d % MaxReg;
    while (t.tabla[p] != NULL && t.tabla[p]->esta)
    {
        p = p + 1;
        p = p % MaxReg;        /* considera array como circular */
    }
    return p;
}

Producto *buscar(TablaDispersa t, const char *clave)
{
    Producto *pr;
    int p;
    int d, cont;               /* cont: posiciones revisadas */
    int encontrado;
    d = transforma(clave);
    /* se aplica aritmética modular para obtener dirección base */
    p = d % MaxReg;
    cont = 1;
    encontrado = 0;
    while (t.tabla[p] != NULL && !encontrado && cont <= MaxReg)
    {
        if (strcmp(t.tabla[p]->cod_prod, clave) == 0   /* CORRECCIÓN: "t.tabla[p → cod_prod" */
            && (t.tabla[p]->esta))
            encontrado = 1;
        else
        {
            p = p + 1;
            p = p % MaxReg;    /* considera array como circular */
            cont = cont + 1;
        }
    }
    if (encontrado)
        pr = t.tabla[p];
    else
        pr = NULL;
    return pr;
}

void insertar(TablaDispersa *t, Producto r)
{
    Producto *p;
    int posicion;
    if ((*t).factorCarga < 1)
    {
        p = buscar(*t, r.cod_prod);
        if (p == NULL)         /* Si no esta */
        {
            /* se busca una posicion de inserción */
            posicion = direccion(*t, r.cod_prod);
            if ((*t).tabla[posicion] == NULL)
                /* nunca ha habido elemento en esa posición */
                (*t).tabla[posicion] = (Producto *)malloc(sizeof(Producto));
            strcpy((*t).tabla[posicion]->cod_prod, r.cod_prod);
            strcpy((*t).tabla[posicion]->proveedor, r.proveedor);
            (*t).tabla[posicion]->precio = r.precio;
            (*t).tabla[posicion]->cantidad = r.cantidad;
            (*t).tabla[posicion]->esta = 1;
            (*t).numElementos++;
            (*t).factorCarga = ((double)(*t).numElementos) / MaxReg;
            if ((*t).factorCarga > 0.5)
                printf("Factor de   carga = %f \n", (*t).factorCarga);
        }
        else
            printf("Ya existe\n");
    }
}

void borrar(TablaDispersa *t, const char *clave)
{
    Producto *p;
    p = buscar(*t, clave);
    if (p != NULL)
        p->esta = 0;           /* baja lógica */
    (*t).numElementos--;       /* OBSERVACIÓN: fuera del if */
    (*t).factorCarga = ((*t).numElementos) / MaxReg;   /* OBSERVACIÓN: división entera */
}

void salidaDatos(Producto pr)
{
    printf("Codigo: %s, ", pr.cod_prod);
    printf("Proveedor: %s, ", pr.proveedor);
    printf("Precio: %d, ", pr.precio);
    printf("Cantidad; %d. \n", pr.cantidad);
}

void consulta(TablaDispersa t, const char *clave)
{
    Producto *pr;
    pr = buscar(t, clave);
    if (pr != NULL)
        salidaDatos(*pr);
    else
        printf("No esta\n");
}

void mostrar(TablaDispersa t)
{
    int i;
    for (i = 0; i <= MaxReg - 1; i++)
        if (t.tabla[i] != NULL && (t.tabla[i]->esta))
        {
            printf("Posicion %d ", i);
            salidaDatos(*t.tabla[i]);
        }
}

/* AÑADIDO: main de prueba. "A12" y "21A" suman lo mismo: colisión. */
int main(void)
{
    TablaDispersa t;
    Producto r[] = {{"A12", "Sur", 150, 10, 1}, {"21A", "Norte", 90, 4, 1},
                    {"B07", "Este", 300, 1, 1}, {"A12", "Otro", 1, 1, 1}};
    int i;
    crear(&t);
    for (i = 0; i < 4; i++)
        insertar(&t, r[i]);    /* el último ya existe */
    mostrar(t);
    consulta(t, "21A");
    borrar(&t, "A12");
    consulta(t, "A12");
    insertar(&t, r[3]);        /* reutiliza la posición dada de baja */
    mostrar(t);
    return 0;
}
