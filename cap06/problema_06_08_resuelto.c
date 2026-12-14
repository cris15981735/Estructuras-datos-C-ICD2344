/*
 * Problema 6.8 (resuelto) - Capítulo 6, "Problemas avanzados"
 * Páginas 145-150
 *
 * Enunciado:
 *   Implementar el método de ordenación por mezcla directa con dos archivos
 *   auxiliares de un archivo binario que contiene, la siguiente información:
 *   código del producto (de tipo entero), cantidad y descuento.
 *
 * Los datos de prueba se generan al azar (función Crear), así que la
 * salida no se puede comparar valor a valor; se comprueba que queda
 * ordenada por código.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define True 1
#define False 0

/* Registro de tamaño fijo (igual que en el problema 6.6). */
typedef struct
{
    int cod;
    int cant;
    int dto;
} reg;

void Crear(char nombre[]);
void Mostrar(char nombre[]);
void OrdenarPorMezclaDirecta(char nombre[]);
void Partir(char nombre[], char nombre1[], char nombre2[], long longsec);
void Mezclar(char nombre1[], char nombre2[], char nombre[], long longsec);
void CalcularLongitud(char nombre[], long *longitud);

int main(void)
{
    Crear("Fdt.dat");
    OrdenarPorMezclaDirecta("Fdt.dat");
    Mostrar("Fdt.dat");
    getchar();
    return 0;
}

/* Mezcla directa: con secuencias de longitud 1, 2, 4, ... reparte el
   archivo alternando secuencias en aux1 y aux2, y luego las mezcla de dos
   en dos sobre el original. Cada pasada duplica la longitud de las
   secuencias ordenadas; termina cuando superan el número de registros. */
void OrdenarPorMezclaDirecta(char nombre[])
{
    long longitud;   /* número de registros del archivo */
    long longsec;    /* longitud de las secuencias en esta pasada */

    CalcularLongitud(nombre, &longitud);
    longsec = 1;
    while (longsec <= longitud)
    {
        Partir(nombre, "aux1.dat", "aux2.dat", longsec);
        Mezclar("aux1.dat", "aux2.dat", nombre, longsec);
        longsec = longsec * 2;
    }
    /* se borran los archivos auxiliares */
    remove("aux1.dat");
    remove("aux2.dat");
}

/* Parte el archivo en secuencias de longsec registros, alternando entre
   nombre1 y nombre2. */
void Partir(char nombre[], char nombre1[], char nombre2[], long longsec)
{
    long i;            /* registros escritos de la secuencia actual */
    int nerr;          /* fread: 1 si leyó, 0 al final */
    int sw;            /* True: escribir en f1; False: en f2 */
    FILE *f, *f1, *f2;
    reg auxi;          /* registro leído */

    if ((f = fopen(nombre, "rb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    if ((f1 = fopen(nombre1, "wb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    if ((f2 = fopen(nombre2, "wb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    i = 0;
    sw = True;
    nerr = fread(&auxi, sizeof(reg), 1, f);
    while (nerr)
    {
        if (sw)
            fwrite(&auxi, sizeof(reg), 1, f1);
        else
            fwrite(&auxi, sizeof(reg), 1, f2);
        i = i + 1;
        if (i == longsec)   /* secuencia completa: cambia de archivo */
        {
            sw = !sw;
            i = 0;
        }
        nerr = fread(&auxi, sizeof(reg), 1, f);
    }
    fclose(f);
    fclose(f1);
    fclose(f2);
}

/* Mezcla, de dos en dos, secuencias de longsec registros de nombre1 y
   nombre2 sobre nombre. i y j cuentan lo tomado de cada secuencia; al
   llegar ambas a longsec (o al final) se pasa al siguiente par. */
void Mezclar(char nombre1[], char nombre2[], char nombre[], long longsec)
{
    FILE *f, *f1, *f2;
    int i, j;          /* registros tomados de la secuencia de f1 y de f2 */
    int fin1, fin2;    /* True cuando f1 / f2 se agotan */
    reg auxi1, auxi2;  /* registro actual de cada archivo */

    if ((f = fopen(nombre, "wb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    if ((f1 = fopen(nombre1, "rb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    if ((f2 = fopen(nombre2, "rb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    i = 0; j = 0; fin1 = False; fin2 = False;
    /* fread devuelve 0 cuando se alcanza el fin de archivo y no puede leer */
    fin1 = !fread(&auxi1, sizeof(reg), 1, f1);
    fin2 = !fread(&auxi2, sizeof(reg), 1, f2);
    while (!fin1 || !fin2)
    {
        /* mezcla mientras queden elementos en ambas secuencias */
        while (!fin1 && !fin2 && (i < longsec) && (j < longsec))
        {
            if (auxi1.cod < auxi2.cod)
            {
                fwrite(&auxi1, sizeof(reg), 1, f);
                fin1 = !fread(&auxi1, sizeof(reg), 1, f1);
                i = i + 1;
            }
            else
            {
                fwrite(&auxi2, sizeof(reg), 1, f);
                fin2 = !fread(&auxi2, sizeof(reg), 1, f2);
                j = j + 1;
            }
        }
        /* copia lo que quede de la secuencia no agotada */
        while (!fin1 && (i < longsec))
        {
            fwrite(&auxi1, sizeof(reg), 1, f);
            fin1 = !fread(&auxi1, sizeof(reg), 1, f1);
            i = i + 1;
        }
        while (!fin2 && (j < longsec))
        {
            fwrite(&auxi2, sizeof(reg), 1, f);
            fin2 = !fread(&auxi2, sizeof(reg), 1, f2);
            j = j + 1;
        }
        i = 0; j = 0;
    }
    fclose(f);
    fclose(f1);
    fclose(f2);
}

/* Número de registros = tamaño del archivo / tamaño de un registro. */
void CalcularLongitud(char nombre[], long *longitud)
{
    FILE *f;
    if ((f = fopen(nombre, "rb")) == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    fseek(f, 0L, SEEK_END);
    *longitud = ftell(f) / sizeof(reg);
    fclose(f);
}

/* Solo para probar el algoritmo: crea un archivo desordenado con datos
   al azar (se supone que en la práctica el archivo ya existe). */
void Crear(char nombre[])
{
    int i, cuantos;   /* cuantos: número de registros (1..20) */
    reg r;
    FILE *f;

    f = fopen(nombre, "wb");
    if (f == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    srand((unsigned) time(NULL));
    cuantos = rand() % 20 + 1;
    for (i = 1; i <= cuantos; i++)
    {
        r.cod = rand() % 30 + 1;
        r.cant = rand() % 100 + 1;
        r.dto = rand() % 3 * 5;
        fwrite(&r, sizeof(reg), 1, f);
    }
    fclose(f);
}

void Mostrar(char nombre[])
{
    reg r;
    FILE *f;

    f = fopen(nombre, "rb");
    if (f == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    printf("\nCod. Cant. Dto.\n");
    if (!feof(f))
        fread(&r, sizeof(reg), 1, f);
    while (!feof(f))
    {
        printf(" %2d    %3d   %2d \n", r.cod, r.cant, r.dto);
        fread(&r, sizeof(reg), 1, f);
    }
    fclose(f);
}
