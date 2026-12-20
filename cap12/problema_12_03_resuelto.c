/*
 * Problema 12.3 (resuelto) - Capítulo 12, "Problemas avanzados"
 * Páginas 283-285
 *
 * Enunciado:
 *   Una tienda necesita un programa que le permita almacenar, borrar y
 *   consultar la siguiente información sobre los 100 artículos que puede
 *   vender: unidades, precio, identificación y fecha de caducidad. El
 *   programa deberá efectuar también la creación del archivo. Para mejorar
 *   el tiempo de acceso a los registros el archivo se construirá aplicando
 *   las técnicas hash y el direccionamiento por encadenamiento para resolver
 *   colisiones.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 285),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO (supuestos no dichos en el libro): nombres de archivo
 *   articulos.dat e indice.dat, M = 100 direcciones (dos dígitos) y fecha
 *   de caducidad como texto dd/mm/aaaa.
 *
 * La Figura 12.2 (estructura multienlazada) se transcribe como texto.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * En este problema es necesario crear un vector con tantos elementos como valores pueda devolver la función hash utilizada.
 * Cada elemento del vector será un puntero a una lista enlazada, y cada lista enlazada almacenará las diversas posiciones donde
 * se han situado en el archivo de datos los registros a los que corresponde un determinado valor de función hash. Los regis-
 * tros, cuando se vayan añadiendo, se colocarán siempre en la primera dirección disponible del archivo. En la Figura 12.2
 * puede verse la estructura de datos necesaria.
 *
 * [Figura 12.2 transcrita a texto. V es un vector de m punteros (índices
 *  0 a m-1); cada uno apunta a una lista enlazada de posiciones del archivo
 *  de datos ([dato|sig] es un nodo; NULL marca el final):]
 *
 *     V (vector)
 *       0         -> [ | ] -> [ | ] -> [ | ] -> NULL
 *       1         -> [ | ] -> [PR| ] -> NULL       <- V[hash(k)]
 *       ....      -> NULL
 *       (celda en blanco en la figura)
 *       m-1       -> [ | ] -> [ | ] -> NULL
 *
 *   Si R es un registro con la clave k, hash (k) será el número de lista
 *   enlazada que contendrá la ubicación de dicho registro (PR).
 *
 *                                                   Figura 12.2. Estructura multienlazada.
 *
 *      Al añadir un registro R con clave k, éste se almacenará en la primera posición libre del archivo y, a continuación, se
 * colocará dicha posición en la lista V[hash(k)]. La posición que ocupa el registro R en el archivo de datos no guarda rela-
 * ción el valor devuelto por hash(k), pues, como se ha dicho, el registro se sitúa siempre en la primera posición libre del
 * archivo.
 *      La búsqueda de un registro R no es más que la búsqueda de un nodo en una lista enlazada. Con la función hash(k) se
 * obtendrá la lista que le corresponde, después se busca en dicha lista.
 *      La eliminación de un registro puede consistir en localizar, aplicando la función hash, su lista enlazada en el vector de
 * listas y, a continuación, eliminarlo de la misma. Es una baja lógica; físicamente se deja en el archivo.
 *      Al terminar se almacenará en un archivo auxiliar la información necesaria para poder reconstruir el vector de listas la
 * próxima vez que se necesite trabajar con el archivo. Este archivo tiene por tanto todos sus elementos de tipo entero. El pri-
 * mer registro es el número de direcciones hash. En el segundo registro se graba la siguiente posición libre del archivo de
 * datos, para así empezar a grabar a partir de ésta. El resto responden a esta secuencia: índice en el vector, número de regis-
 * tros de la lista y posición de cada registro en el archivo de datos. Repitiéndose esta secuencia por cada índice del vector, que
 * es lo mismo que decir por cada valor de la función hash. Siempre que el trabajo con el archivo de datos termina se sobres-
 * cribe este archivo auxiliar y siempre que el proceso se inicie hay que leerlo para reconstruir la estructura multienlazada.
 *      El campo clave es el identificador del artículo, consta de 5 dígitos. La función hash que se aplica responde a la técnica
 * de "mitad del cuadrado": una vez elevado al cuadrado el campo clave, la dirección hash se corresponde con los dos dígitos
 * centrales.
 *
 * Codificación (Se encuentra en la página Web del libro)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 100                  /* direcciones hash: dos dígitos, 0..99 */
#define MAXART 100             /* artículos que vende la tienda */
#define DATOS "articulos.dat"  /* archivo de datos (binario) */
#define AUXILIAR "indice.dat"  /* archivo auxiliar (enteros, texto) */

typedef struct
{
    int identificacion;        /* clave: 5 dígitos */
    int unidades;
    float precio;
    char caducidad[11];        /* dd/mm/aaaa */
} Articulo;

/* Nodo de una lista: posición de un registro en el archivo de datos */
typedef struct NodoL
{
    int pos;
    struct NodoL *sig;
} NodoL;

NodoL *V[M];                   /* vector de listas (Figura 12.2) */
int siguienteLibre;            /* primera posición libre del archivo */

/* Mitad del cuadrado: se eleva la clave al cuadrado y se toman los dos
   dígitos centrales. long long porque 99999^2 no cabe en 32 bits. */
int hash(int clave)
{
    char cifras[24];
    int lon, medio;
    lon = sprintf(cifras, "%lld", (long long)clave * clave);
    if (lon < 2)
        return cifras[0] - '0';
    medio = lon / 2 - 1;       /* primer dígito central */
    return (cifras[medio] - '0') * 10 + (cifras[medio + 1] - '0');
}

void insertarLista(NodoL **l, int pos)   /* inserta al principio */
{
    NodoL *n = malloc(sizeof(NodoL));
    if (n == NULL)
    {
        puts("Sin memoria");
        exit(1);
    }
    n->pos = pos;
    n->sig = *l;
    *l = n;
}

/* Lee el artículo que está en la posición pos del archivo de datos */
void leerArticulo(FILE *f, int pos, Articulo *a)
{
    fseek(f, (long)pos * (long)sizeof(Articulo), SEEK_SET);
    if (fread(a, sizeof(Articulo), 1, f) != 1)
    {
        puts("Error de lectura");
        exit(1);
    }
}

/* Busca la clave: devuelve el enlace que apunta a su nodo (para poder
   borrarlo) o NULL si no está. */
NodoL **buscar(FILE *f, int clave)
{
    NodoL **p = &V[hash(clave)];
    Articulo a;
    while (*p != NULL)
    {
        leerArticulo(f, (*p)->pos, &a);
        if (a.identificacion == clave)
            return p;
        p = &(*p)->sig;
    }
    return NULL;
}

/* Reconstruye el vector de listas desde el archivo auxiliar. Formato:
   número de direcciones, siguiente libre y, por cada índice, índice,
   número de registros y sus posiciones. Si no existe, empieza vacío. */
void leerAuxiliar(void)
{
    FILE *f = fopen(AUXILIAR, "r");
    int m, i, k, cuantos, pos;
    for (i = 0; i < M; i++)
        V[i] = NULL;
    siguienteLibre = 0;
    if (f == NULL)
        return;
    if (fscanf(f, "%d %d", &m, &siguienteLibre) == 2 && m == M)
        while (fscanf(f, "%d %d", &i, &cuantos) == 2 && i >= 0 && i < M)
            for (k = 0; k < cuantos && fscanf(f, "%d", &pos) == 1; k++)
                insertarLista(&V[i], pos);
    fclose(f);
}

/* Sobrescribe el archivo auxiliar y libera las listas */
void grabarAuxiliar(void)
{
    FILE *f = fopen(AUXILIAR, "w");
    NodoL *p, *aux;
    int i, cuantos;
    if (f == NULL)
    {
        puts("No se puede grabar el archivo auxiliar");
        exit(1);
    }
    fprintf(f, "%d\n%d\n", M, siguienteLibre);
    for (i = 0; i < M; i++)
    {
        for (cuantos = 0, p = V[i]; p != NULL; p = p->sig)
            cuantos++;
        if (cuantos == 0)
            continue;
        fprintf(f, "%d %d", i, cuantos);
        for (p = V[i]; p != NULL; p = aux)
        {
            fprintf(f, " %d", p->pos);
            aux = p->sig;
            free(p);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int alta(FILE *f, Articulo a)
{
    if (buscar(f, a.identificacion) != NULL)
        return 0;              /* clave repetida */
    if (siguienteLibre >= MAXART)
        return -1;
    /* el registro va a la primera posición libre, no a hash(clave) */
    fseek(f, (long)siguienteLibre * (long)sizeof(Articulo), SEEK_SET);
    fwrite(&a, sizeof(Articulo), 1, f);
    fflush(f);
    insertarLista(&V[hash(a.identificacion)], siguienteLibre);
    siguienteLibre++;
    return 1;
}

int baja(FILE *f, int clave)   /* baja lógica: se quita de la lista */
{
    NodoL **p = buscar(f, clave), *borrar;
    if (p == NULL)
        return 0;
    borrar = *p;
    *p = borrar->sig;
    free(borrar);
    return 1;
}

void escribir(Articulo a)
{
    printf("%05d  unidades %d  precio %.2f  caduca %s\n", a.identificacion,
           a.unidades, a.precio, a.caducidad);
}

int main(void)
{
    FILE *f;                   /* archivo de datos */
    char op;                   /* opción del menú */
    Articulo a;
    NodoL **p;
    int clave;
    leerAuxiliar();
    /* "r+b" si ya existe; si no, se crea con "w+b" */
    if ((f = fopen(DATOS, "r+b")) == NULL && (f = fopen(DATOS, "w+b")) == NULL)
    {
        puts("No se puede abrir el archivo de datos");
        return 1;
    }
    for (;;)
    {
        printf("A)lta  B)aja  C)onsulta  F)in: ");
        if (scanf(" %c", &op) != 1 || op == 'F' || op == 'f')
            break;
        switch (op)
        {
        case 'A': case 'a':
            printf("Identificación (5 dígitos), unidades, precio, caducidad: ");
            if (scanf("%d %d %f %10s", &a.identificacion, &a.unidades,
                      &a.precio, a.caducidad) != 4 ||
                a.identificacion < 0 || a.identificacion > 99999)
            {
                puts("Datos no válidos");
                break;
            }
            switch (alta(f, a))
            {
            case 1: printf("Alta en la lista %d\n", hash(a.identificacion)); break;
            case 0: puts("Ya existe"); break;
            default: puts("Archivo lleno");
            }
            break;
        case 'B': case 'b':
        case 'C': case 'c':
            printf("Identificación: ");
            if (scanf("%d", &clave) != 1)
                break;
            if (op == 'B' || op == 'b')
                puts(baja(f, clave) ? "Baja hecha" : "No existe");
            else if ((p = buscar(f, clave)) != NULL)
            {
                leerArticulo(f, (*p)->pos, &a);
                escribir(a);
            }
            else
                puts("No existe");
            break;
        }
    }
    fclose(f);
    grabarAuxiliar();          /* para reconstruir V la próxima vez */
    return 0;
}
