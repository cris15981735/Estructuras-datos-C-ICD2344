/*
 * Problema 6.7 (resuelto) - Capítulo 6, "Problemas avanzados"
 * Páginas 139-145
 *
 * Enunciado:
 *   Una farmacia mantiene su stock de medicamentos en un archivo de texto,
 *   donde almacena el código, nombre, precio, IVA, stock, stock máximo,
 *   stock mínimo y proveedor de cada uno de sus productos. La estructura del
 *   archivo es la mostrada en la figura.
 *     (Figura, archivo FARMACIA.TXT:)
 *       12 Aspirina 1 6 40 7 Bayer
 *       6 Gelocatil 2 6 100 10 Gelos
 *   Considerar como campo clave el código del producto y escribir un
 *   programa que ordene el archivo por el método de mezcla equilibrada
 *   múltiple.
 *
 * Cambios de portabilidad respecto al libro:
 *   - Modos de fopen "rt"/"wt" -> "r"/"w" ("t" no es estándar).
 * Correcciones:
 *   - Faltaba #include <stdlib.h> (para exit).
 *   - Los arrays de nombres, archivos y registros se indexan de 1 a total,
 *     pero se declaraban de tamaño total (índices 0..total-1): asignar y
 *     borrar escribían fuera del array. Se declaran de tamaño total + 1.
 *   - La variable pausa se asignaba y no se usaba: se descarta el valor.
 * OBSERVACIÓN: el enunciado menciona un campo stock, pero el registro del
 *   libro (y la figura) tiene 7 campos: código, nombre, precio, IVA, stock
 *   máximo, stock mínimo y proveedor. Se conserva el código del libro.
 *   El archivo farmacia.txt de esta carpeta trae las dos líneas de la figura.
 */
#include <stdio.h>
#include <stdlib.h>   /* CORRECCIÓN: faltaba (exit) */
#include <string.h>

#define True 1
#define False 0
#define longitud 81       /* largo máximo de un nombre de archivo */
#define totalentrada 3    /* archivos de entrada (y de salida) de la mezcla */
#define total 7           /* archivos auxiliares con nombre (aux1..aux7) */

/* Un producto (una línea del archivo). */
typedef struct
{
    int cod;
    char nombre[10];
    int precio, iva, stockmax, stockmin;
    char proveedor[10];
} datos;

/* Producto + marca usada en la mezcla:
   ' ' disponible, 'f' archivo terminado, 's' congelado (no cabe en la
   secuencia que se está escribiendo). */
typedef struct
{
    datos info;
    char marca;
} reg;

void asignar(char auxi[][longitud]);
void partir(char nombre[], char auxi[][longitud], int primeroentrada, int *numsecdistr);
void mezclar(char auxi[][longitud], int primeroentrada, int primerosalida, int *numsecdistr);
void abrirescritura(char auxi[][longitud], int primero, FILE *a[]);
void abrirlectura(char auxi[][longitud], int primero, FILE *a[]);
void cerrar(FILE *a[], int primero);
int menor(reg r[], int primeroentrada);
void descongelar(reg r[], int primeroentrada);
void intercambiar(int *primeroentrada, int *primerosalida);
void borrar(char auxi[][longitud], int primeroentrada);

/* Reparte el archivo en secuencias crecientes y las mezcla de 3 en 3
   hasta que queda una sola secuencia (archivo ordenado). Las entradas son
   los archivos primeroentrada..primeroentrada+2 y las salidas
   primerosalida..primerosalida+2; tras cada mezcla se intercambian. */
int main(void)
{
    char nombre[longitud];                  /* archivo que se ordena */
    char auxi[total + 1][longitud];         /* CORRECCIÓN: antes [total] */
    int primeroentrada, primerosalida;      /* primer archivo de cada grupo */
    int numsecdistr;                        /* secuencias escritas en la pasada */

    asignar(auxi);
    primeroentrada = 1;
    primerosalida = totalentrada + 1;
    numsecdistr = 0;
    strcpy(nombre, "farmacia.txt");
    partir(nombre, auxi, primeroentrada, &numsecdistr);
    while (numsecdistr > 1)
    {
        numsecdistr = 0;
        mezclar(auxi, primeroentrada, primerosalida, &numsecdistr);
        intercambiar(&primeroentrada, &primerosalida);
    }
    /* el resultado está en el primer archivo de entrada */
    remove("farmacia.txt");
    rename(auxi[primeroentrada], "farmacia.txt");
    borrar(auxi, primeroentrada);
    printf("FIN\n");
    (void) getc(stdin);   /* CORRECCIÓN: antes pausa = getc(stdin) sin usar pausa */
    return 0;
}

/* auxi[i] = "aux" + dígito i + ".txt", para i = 1..total. */
void asignar(char auxi[][longitud])
{
    int i;
    int columna;   /* posición donde va el dígito */
    for (i = 1; i <= total; i++)
    {
        strcpy(auxi[i], "aux");
        columna = strlen(auxi[i]);
        auxi[i][columna] = '0' + i;
        auxi[i][columna + 1] = '\0';
        strcat(auxi[i], ".txt");
    }
}

/* Toma secuencias crecientes de máxima longitud y las copia por turno en
   los archivos de entrada. Devuelve el número de secuencias distribuidas. */
void partir(char nombre[], char auxi[][longitud], int primeroentrada, int *numsecdistr)
{
    FILE *f;                 /* archivo original */
    FILE *a[total + 1];      /* CORRECCIÓN: antes [total] */
    int crece;               /* True mientras la secuencia actual crece */
    datos r;                 /* producto leído */
    int ant;                 /* código anterior, para detectar el fin de secuencia */
    int i;                   /* archivo donde se escribe */
    int err;                 /* resultado de fscanf (EOF al terminar) */

    f = fopen(nombre, "r");   /* CAMBIO: antes "rt" */
    if (f == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    abrirescritura(auxi, primeroentrada, a);
    i = primeroentrada;
    err = fscanf(f, "%d%s%d%d%d%d%s", &r.cod, r.nombre, &r.precio, &r.iva,
                 &r.stockmax, &r.stockmin, r.proveedor);
    while (err != EOF)
    {
        ant = r.cod;
        crece = True;
        while (crece && err != EOF)
        {
            if (ant <= r.cod)
            {
                fprintf(a[i], "%d %s %d %d %d %d %s\n", r.cod, r.nombre,
                        r.precio, r.iva, r.stockmax, r.stockmin, r.proveedor);
                ant = r.cod;
                err = fscanf(f, "%d%s%d%d%d%d%s", &r.cod, r.nombre, &r.precio,
                             &r.iva, &r.stockmax, &r.stockmin, r.proveedor);
            }
            else
                crece = False;   /* r queda leído para la próxima secuencia */
        }
        *numsecdistr = *numsecdistr + 1;
        i = i + 1;   /* siguiente archivo, en círculo */
        if (i > totalentrada)
            i = 1;
    }
    cerrar(a, primeroentrada);
    fclose(f);
}

void abrirescritura(char auxi[][longitud], int primero, FILE *a[])
{
    int i;
    for (i = primero; i <= primero + totalentrada - 1; i++)
    {
        a[i] = fopen(auxi[i], "w");   /* CAMBIO: antes "wt" */
        if (a[i] == NULL)
        {
            puts("\nError en la operación de abrir archivo.");
            exit(-1);
        }
    }
}

/* Mezcla las entradas en las salidas, una secuencia creciente cada vez y
   rotando el archivo de salida. En cada paso escribe el menor código
   disponible; si el siguiente de ese archivo es menor que el recién
   escrito, se congela hasta la próxima secuencia. Cuando todos están
   congelados o terminados, la secuencia acaba. */
void mezclar(char auxi[][longitud], int primeroentrada, int primerosalida, int *numsecdistr)
{
    /* r[i]: registro actual del archivo i, con su marca */
    reg r[total + 1];        /* CORRECCIÓN: antes [total] */
    int ant;                 /* último código escrito */
    int i;                   /* archivo de entrada con el menor código */
    int j;                   /* archivo de salida actual */
    int hanterminado;        /* archivos de entrada agotados */
    int numcongelados;       /* agotados + congelados en esta secuencia */
    int err;                 /* resultado de fscanf */
    FILE *a[total + 1];      /* CORRECCIÓN: antes [total] */

    abrirlectura(auxi, primeroentrada, a);
    abrirescritura(auxi, primerosalida, a);
    j = primerosalida;
    hanterminado = 0;
    /* primer registro de cada entrada */
    for (i = primeroentrada; i <= primeroentrada + totalentrada - 1; i++)
    {
        err = fscanf(a[i], "%d%s%d%d%d%d%s", &r[i].info.cod, r[i].info.nombre,
                     &r[i].info.precio, &r[i].info.iva, &r[i].info.stockmax,
                     &r[i].info.stockmin, r[i].info.proveedor);
        r[i].marca = ' ';
        if (err == EOF)
        {
            hanterminado = hanterminado + 1;
            r[i].marca = 'f';
        }
    }
    while (hanterminado < totalentrada)
    {
        numcongelados = hanterminado;
        while (numcongelados < totalentrada)   /* una secuencia de salida */
        {
            i = menor(r, primeroentrada);
            fprintf(a[j], "%d %s %d %d %d %d %s\n", r[i].info.cod,
                    r[i].info.nombre, r[i].info.precio, r[i].info.iva,
                    r[i].info.stockmax, r[i].info.stockmin, r[i].info.proveedor);
            ant = r[i].info.cod;
            err = fscanf(a[i], "%d%s%d%d%d%d%s", &r[i].info.cod, r[i].info.nombre,
                         &r[i].info.precio, &r[i].info.iva, &r[i].info.stockmax,
                         &r[i].info.stockmin, r[i].info.proveedor);
            if (err == EOF)
            {
                hanterminado = hanterminado + 1;
                r[i].marca = 'f';
                numcongelados = numcongelados + 1;
            }
            else if (r[i].info.cod < ant)   /* no cabe en esta secuencia */
            {
                r[i].marca = 's';
                numcongelados = numcongelados + 1;
            }
            else
                r[i].marca = ' ';
        }
        *numsecdistr = *numsecdistr + 1;
        j = j + 1;   /* siguiente archivo de salida, en círculo */
        if (j > primerosalida + totalentrada - 1)
            j = primerosalida;
        descongelar(r, primeroentrada);
    }
    cerrar(a, primeroentrada);
    cerrar(a, primerosalida);
}

/* Índice del registro no marcado con menor código. */
int menor(reg r[], int primeroentrada)
{
    int j, min;   /* min: candidato a menor */
    min = primeroentrada;
    while (r[min].marca != ' ')   /* primer registro disponible */
        min = min + 1;
    for (j = min + 1; j <= primeroentrada + totalentrada - 1; j++)
        if (r[j].marca == ' ')
            if (r[j].info.cod < r[min].info.cod)
                min = j;
    return min;
}

void abrirlectura(char auxi[][longitud], int primero, FILE *a[])
{
    int i;
    for (i = primero; i <= primero + totalentrada - 1; i++)
    {
        a[i] = fopen(auxi[i], "r");   /* CAMBIO: antes "rt" */
        if (a[i] == NULL)
        {
            puts("\nError en la operación de abrir archivo.");
            exit(-1);
        }
    }
}

void cerrar(FILE *a[], int primero)
{
    int i;
    for (i = primero; i <= primero + totalentrada - 1; i++)
        fclose(a[i]);
}

/* Quita la marca de congelado: empieza una secuencia nueva. */
void descongelar(reg r[], int primeroentrada)
{
    int i;
    for (i = primeroentrada; i <= primeroentrada + totalentrada - 1; i++)
        if (r[i].marca == 's')
            r[i].marca = ' ';
}

void intercambiar(int *primeroentrada, int *primerosalida)
{
    int auxi;   /* temporal */
    auxi = *primeroentrada;
    *primeroentrada = *primerosalida;
    *primerosalida = auxi;
}

/* Borra los auxiliares salvo primeroentrada, que ya fue renombrado como
   resultado final. */
void borrar(char auxi[][longitud], int primeroentrada)
{
    int i;
    for (i = 1; i <= total; i++)
        if (i != primeroentrada)
            remove(auxi[i]);
}
