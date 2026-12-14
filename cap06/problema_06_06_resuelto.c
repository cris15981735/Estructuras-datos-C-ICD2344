/*
 * Problema 6.6 (resuelto) - Capítulo 6, "Problemas básicos"
 * Páginas 136-139
 *
 * Enunciado:
 *   Supuesto un archivo binario en el que la información ha sido almacenada
 *   de forma secuencial y cuyos registros tienen los campos: código (de tipo
 *   entero), cantidad y descuento. Escribir un algoritmo que ordene los
 *   registros de modo ascendente por el código, teniendo en cuenta que dicho
 *   archivo es tan grande que no cabe en memoria para su clasificación.
 *
 * Correcciones:
 *   - main terminaba con "return 0; fclose(f);": fclose nunca se ejecutaba.
 *     Se cierra el archivo antes de return.
 * La salida del libro corresponde a datos aleatorios; no se puede comparar
 * valor a valor. Se comprueba que el listado sale ordenado por código.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define True 1
#define False 0

/* Registro de tamaño fijo: el registro j empieza en el byte
   (j-1) * sizeof(reg), así que se puede ir a él con fseek. */
typedef struct
{
    int cod;
    int cant;
    int dto;
} reg;

void Crear(FILE *f);
void Mostrar(FILE *f);

/* Shell sobre el archivo: igual que en un array, pero cada acceso a la
   posición j es un fseek + fread/fwrite. Así no hace falta cargar todo el
   archivo en memoria: solo hay dos registros a la vez (auxi1 y auxi2). */
int main(void)
{
    FILE *f;              /* archivo de datos */
    long n;               /* número de registros */
    long salto, j;        /* distancia de comparación y posición (desde 1) */
    reg auxi1, auxi2;     /* registros en j y j + salto */
    int ordenado;         /* True si una pasada no hizo intercambios */

    /* "rb+": abre si existe; si no, "wb+" lo crea y se rellena */
    f = fopen("Fdd.dat", "rb+");
    if (f == NULL)
    {
        f = fopen("Fdd.dat", "wb+");
        if (f == NULL)
        {
            puts("\nError en la operación de abrir archivo.");
            exit(-1);
        }
        Crear(f);
    }
    fseek(f, 0L, SEEK_END);
    n = ftell(f) / sizeof(reg);   /* bytes / tamaño de registro */
    salto = n;
    while (salto > 1)
    {
        salto = salto / 2;
        do
        {
            ordenado = True;
            for (j = 1; j <= n - salto; j++)
            {
                fseek(f, (j - 1) * sizeof(reg), SEEK_SET);
                fread(&auxi1, sizeof(reg), 1, f);
                fseek(f, (j + salto - 1) * sizeof(reg), SEEK_SET);
                fread(&auxi2, sizeof(reg), 1, f);
                if (auxi1.cod > auxi2.cod)
                {
                    /* intercambio: cada uno se escribe en la posición del otro */
                    fseek(f, (j - 1) * sizeof(reg), SEEK_SET);
                    fwrite(&auxi2, sizeof(reg), 1, f);
                    fseek(f, (j + salto - 1) * sizeof(reg), SEEK_SET);
                    fwrite(&auxi1, sizeof(reg), 1, f);
                    ordenado = False;
                }
            }
        } while (!ordenado);
    }
    Mostrar(f);
    getchar();
    fclose(f);   /* CORRECCIÓN: en el libro iba después de return */
    return 0;
}

/* Los datos del archivo se generan al azar: no se piden al usuario.
   Los descuentos solo pueden valer 0, 5 o 10. */
void Crear(FILE *f)
{
    int i;
    int cuantos;   /* número de registros (1..20) */
    reg r;         /* registro que se escribe */

    /* srand() inicializa el generador con el tiempo actual (time(), en
       segundos desde el 1 de enero de 1970) */
    srand((unsigned) time(NULL));
    cuantos = rand() % 20 + 1;
    for (i = 1; i <= cuantos; i++)
    {
        r.cod = rand() % 30 + 1;
        r.cant = rand() % 100 + 1;
        r.dto = rand() % 3 * 5;   /* (0, 1 o 2) * 5 */
        fwrite(&r, sizeof(reg), 1, f);
    }
}

/* Lista el archivo. Lee antes del bucle para que feof se compruebe
   después de cada lectura y no se muestre un registro de más. */
void Mostrar(FILE *f)
{
    reg r;
    printf("Cod. Cant. Dto.\n");
    fseek(f, 0L, SEEK_SET);
    if (!feof(f))
        fread(&r, sizeof(reg), 1, f);
    while (!feof(f))
    {
        printf(" %2d    %3d   %2d \n", r.cod, r.cant, r.dto);
        fread(&r, sizeof(reg), 1, f);
    }
}
