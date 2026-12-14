/*
 * Problema 6.5 (resuelto) - Capítulo 6, "Problemas básicos"
 * Páginas 134-136
 *
 * Enunciado:
 *   Diseñar un programa efectúe la creación de un archivo inventario de
 *   nombre Stock.dat. El archivo será binario con los registros colocados en
 *   él de forma secuencial. Cada registro tiene los campos nombre, código,
 *   cantidad, precio y fabricante. El programa permitirá también la consulta
 *   de un artículo por el número de código.
 *
 * Cambios de portabilidad respecto al libro:
 *   - gets() (eliminada en C11) -> fgets() + quitar el '\n' final.
 * OBSERVACIONES:
 *   - El código abre "stock.dat" (minúscula); el enunciado dice Stock.dat.
 *     Se conserva el nombre del código.
 *   - Consultar usa while (!feof(F)) antes de leer: tras el último registro
 *     hace una lectura más que falla y compara otra vez el último registro.
 *     El resultado no cambia, pero es un patrón a evitar.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define True 1
#define False 0

/* Registro de tamaño fijo: permite leer y escribir con fread/fwrite. */
typedef struct
{
    char Nombre[30];
    char Fabricante[30];
    char Codigo[6];
    int Precio;
    int Cantidad;
} Regarticulo;

/* AÑADIDO: lee una línea en s (tamaño tam) y quita el salto de línea. */
static void leeLinea(char *s, int tam)
{
    if (fgets(s, tam, stdin) != NULL)
    {
        if (strchr(s, '\n') != NULL)
            s[strcspn(s, "\n")] = '\0';
        else   /* línea más larga que s: se descarta el resto */
            while (getchar() != '\n' && !feof(stdin))
                ;
    }
    else
        s[0] = '\0';
}

/* Espera a que el usuario pulse return. */
void Pausa(void)
{
    int ch;   /* int para poder comparar con EOF */
    printf("\nPulse return para continuar\n");
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/* Pide los datos de un artículo. Recibe puntero porque lo rellena. */
void Creararticulo(Regarticulo *Articulo)
{
    printf("Introduzca nombre: ");
    leeLinea(Articulo->Nombre, sizeof Articulo->Nombre);           /* CAMBIO: gets */
    printf("Introduzca fabricante: ");
    leeLinea(Articulo->Fabricante, sizeof Articulo->Fabricante);   /* CAMBIO: gets */
    printf("Introduzca codigo: ");
    leeLinea(Articulo->Codigo, sizeof Articulo->Codigo);           /* CAMBIO: gets */
    printf("Introduzca precio (numero entero): ");
    scanf("%d", &Articulo->Precio);
    printf("Introduzca cantidad: ");
    scanf("%d", &Articulo->Cantidad);
}

void Mostrararticulo(Regarticulo Articulo)
{
    printf("nombre: %s\n", Articulo.Nombre);
    printf("fabricante: %s\n", Articulo.Fabricante);
    printf("codigo: %s\n", Articulo.Codigo);
    printf("precio; %d\n", Articulo.Precio);
    printf("cantidad: %d\n", Articulo.Cantidad);
}

/* Búsqueda secuencial de un código. fseek vuelve al primer registro para
   que cada consulta recorra el archivo desde el principio. */
void Consultar(FILE *F)
{
    int Hallado;             /* True cuando se encuentra el código */
    Regarticulo Articulo;    /* registro leído */
    char Codigo[6];          /* código buscado */

    printf("\nIntroduzca codigo articulo a buscar: ");
    leeLinea(Codigo, sizeof Codigo);   /* CAMBIO: gets */
    Hallado = False;
    fseek(F, 0L, SEEK_SET);
    while (!feof(F) && !Hallado)   /* ver OBSERVACIÓN en la cabecera */
    {
        fread(&Articulo, sizeof(Articulo), 1, F);
        Hallado = (strcmp(Codigo, Articulo.Codigo) == 0);
    }
    if (Hallado)
        Mostrararticulo(Articulo);
    else
        printf("No existe el codigo "" %s "" en el almacén", Codigo);
    Pausa();
}

/* Pide artículos y los escribe uno tras otro (acceso secuencial). */
void Generarfichero(FILE *F)
{
    int Masdatos;           /* respuesta S/N */
    Regarticulo Articulo;   /* artículo que se escribe */
    do
    {
        Creararticulo(&Articulo);
        fwrite(&Articulo, sizeof(Regarticulo), 1, F);
        printf("\nMas articulos: (S/N) \n");
        while ((Masdatos = getchar()) == '\n')   /* salta saltos de línea pendientes */
            ;
        while (getchar() != '\n')                /* descarta el resto de la línea */
            ;
    } while (Masdatos != 'N' && Masdatos != 'n');
}

int main(void)
{
    FILE *Stock;        /* archivo de inventario */
    int Masconsultas;   /* respuesta S/N */

    /* "wb+": crea el archivo binario y permite escribir y leer */
    Stock = fopen("stock.dat", "wb+");
    if (Stock == NULL)
    {
        puts("\nError en la operación de abrir archivo.");
        exit(-1);
    }
    Generarfichero(Stock);
    do
    {
        Consultar(Stock);
        printf("\nMas consultas: (S/N) \n");
        while ((Masconsultas = getchar()) == '\n')
            ;
        while (getchar() != '\n')
            ;
    } while (Masconsultas != 'N' && Masconsultas != 'n');
    fclose(Stock);
    printf("FIN");
    Pausa();
    return 0;
}
