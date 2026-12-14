/*
 * Problema 12.2 (resuelto) - Capítulo 12, "Problemas básicos"
 * Páginas 278-283
 *
 * Enunciado:
 *   Implementar las rutinas necesarias para la gestión de un archivo
 *   binario para control de personal cuyos registros están formados por los
 *   campos DNI (campo clave), nombre del empleado, departamento y sueldo. Se
 *   desea acceder a los registros directamente por su clave mediante el
 *   empleo de una función hash. El archivo se diseñará para contener 100
 *   registros (más un 27% para colisiones). Utilice una función hash
 *   aritmética modular y el método de exploración lineal para la resolución
 *   de colisiones.
 *
 * Análisis (libro): como el 12.1 pero en un archivo. Si el archivo no
 * existe se crea ("wb+") con MaxReg registros marcados como libres
 * (ocupado = 'L'). En un alta, si la posición que da la función hash está
 * libre ('L') o borrada ('B') se escribe ahí; si está ocupada ('O') se
 * busca secuencialmente la siguiente válida. Para borrar se marca 'B'. El
 * main es una versión simplificada para mostrar el funcionamiento.
 *
 * Correcciones (no compilan):
 *   - buscar: "p = p + 1" sin ';'.
 *   - consulta: "printf ("No esta\n")" sin ';'.
 *   - mostrar: "if (r.ocupado == 'O') }" lleva '}' donde va '{'.
 * Correcciones (valores sin inicializar):
 *   - crear y borrar escriben un registro r del que solo se da valor a
 *     ocupado; el resto es basura y buscar hace strcmp(r.dni, ...) sobre
 *     esos bytes, que pueden no tener un '\0'. Se ponen a cero con memset.
 * CAMBIO: gets (eliminada en C11) pasa a fgets mediante leeLinea;
 *   fflush(stdin) (comportamiento no definido) pasa a descartar el resto
 *   de la línea; strlen se convierte a int en transforma (aviso de signo);
 *   "int main ()" pasa a "int main(void)"; pausa se marca como usada.
 * Ejecución del libro: comprobada, coincide (posiciones 36 y 37; los dos
 *   DNI suman 36). Excepción: el libro muestra "Departamento Ventas" y
 *   "Salario 2600" en la consulta, pero salidaDatos escribe
 *   "Departamento: Ventas" y "Salario: 2600".
 *   El programa crea Personal.dat en la carpeta desde la que se ejecuta;
 *   si ya existe, los DNI repetidos dan "Ya existe".
 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MaxReg 127             /* 100 registros + 27 % para colisiones */

typedef struct
{
    char dni[9], nombre[31], dep[21];   /* DNI (clave), nombre y departamento */
    int sueldo;
    char ocupado;              /* 'L' libre, 'O' ocupado, 'B' borrado */
} TipoR;

void crear(FILE *f)
{
    int j;
    TipoR r;
    memset(&r, 0, sizeof(TipoR));   /* CORRECCIÓN: el resto del registro sin basura */
    for (j = 0; j < MaxReg; j++)
    {
        fseek(f, j * sizeof(TipoR), SEEK_SET);
        r.ocupado = 'L';
        fwrite(&r, sizeof(TipoR), 1, f);
    }
}

/* Suma de los dígitos de la clave */
int transforma(const char *clave)
{
    int j;
    int d = 0;
    for (j = 0; j < (int)strlen(clave); j++)   /* CAMBIO: (int) */
    {
        d = d + clave[j] - '0';
    }
    return d;
}

/* Posición libre o borrada para un alta (-1 si el archivo está lleno) */
int direccion(FILE *f, const char *clave)
{
    int p;
    int cont;                  /* posiciones revisadas */
    TipoR r;
    int d;
    d = transforma(clave);
    /* se aplica aritmética modular para obtener dirección base */
    p = d % MaxReg;
    fseek(f, p * sizeof(TipoR), SEEK_SET);
    fread(&r, sizeof(TipoR), 1, f);
    cont = 0;
    while (r.ocupado == 'O' && cont < MaxReg)
    {
        p = p + 1;
        p = p % MaxReg;        /* considera el archivo circular */
        fseek(f, p * sizeof(TipoR), SEEK_SET);
        fread(&r, sizeof(TipoR), 1, f);
        cont++;
    }
    if (cont == MaxReg)
        p = -1;
    return p;
}

/* Posición del registro con esa clave (-1 si no está) */
int buscar(FILE *f, const char *clave)
{
    TipoR r;
    int p;
    int d;
    int cont;
    int encontrado;
    d = transforma(clave);
    /* se aplica aritmética modular para obtener la dirección base */
    p = d % MaxReg;
    cont = 1;
    fseek(f, p * sizeof(TipoR), SEEK_SET);
    fread(&r, sizeof(TipoR), 1, f);
    if (strcmp(r.dni, clave) == 0 && (r.ocupado == 'O'))
        encontrado = 1;
    else
    {
        encontrado = 0;
        while (r.ocupado != 'L' && !encontrado && cont <= MaxReg)   /* una 'L' corta la búsqueda */
        {
            fseek(f, p * sizeof(TipoR), SEEK_SET);
            fread(&r, sizeof(TipoR), 1, f);
            if (strcmp(r.dni, clave) == 0 && (r.ocupado == 'O'))
                encontrado = 1;
            else
            {
                p = p + 1;     /* CORRECCIÓN: faltaba ';' */
                p = p % MaxReg;   /* considera el array como circular */
                cont = cont + 1;
            }
        }
    }
    if (!encontrado)
        p = -1;
    return p;
}

void insertar(FILE *f, TipoR r)
{
    int p;
    int posicion;
    p = buscar(f, r.dni);
    if (p == -1)               /* Si no esta busca una posicion de inserción */
    {
        posicion = direccion(f, r.dni);
        if (posicion != -1)
        {
            fseek(f, posicion * sizeof(TipoR), SEEK_SET);
            r.ocupado = 'O';
            fwrite(&r, sizeof(TipoR), 1, f);
        }
        else
            printf("No hay sitio\n");
    }
    else
        printf("Ya existe\n");
}

void borrar(FILE *f, const char *clave)
{
    int p;
    TipoR r;
    p = buscar(f, clave);
    if (p != -1)
    {
        memset(&r, 0, sizeof(TipoR));   /* CORRECCIÓN: sin basura */
        r.ocupado = 'B';       /* marca el registro con estatus de baja */
        fseek(f, p * sizeof(TipoR), SEEK_SET);
        fwrite(&r, sizeof(TipoR), 1, f);
    }
}

void salidaDatos(TipoR r)
{
    printf("DNI: %s\n", r.dni);
    printf("Nombre: %s\n", r.nombre);
    printf("Departamento: %s\n", r.dep);
    printf("Salario: %d\n", r.sueldo);
}

void consulta(FILE *f, const char *clave)
{
    int p;
    TipoR r;
    p = buscar(f, clave);
    if (p != -1)
    {
        fseek(f, p * sizeof(TipoR), SEEK_SET);
        fread(&r, sizeof(TipoR), 1, f);
        salidaDatos(r);
    }
    else
        printf("No esta\n");   /* CORRECCIÓN: faltaba ';' */
}

void mostrar(FILE *f)
{
    int i, n;                  /* n: registros del archivo */
    TipoR r;
    fseek(f, 0L, SEEK_END);
    n = (int)ftell(f) / sizeof(TipoR);
    for (i = 0; i <= n - 1; i++)
    {
        fseek(f, i * sizeof(TipoR), SEEK_SET);
        fread(&r, sizeof(TipoR), 1, f);
        if (r.ocupado == 'O')
        {                      /* CORRECCIÓN: el libro pone '}' */
            printf("Posicion %d ", i);
            printf("DNI: %s\n", r.dni);
        }
    }
}

/* CAMBIO: lee una línea con fgets (sustituye a gets). Quita el salto de
   línea y, si la línea no cabía en s, descarta el resto. */
static void leeLinea(char *s, int tam)
{
    int c;
    if (fgets(s, tam, stdin) != NULL)
    {
        if (strchr(s, '\n') != NULL)
            s[strcspn(s, "\n")] = '\0';
        else
            while ((c = getchar()) != '\n' && c != EOF)
                ;
    }
    else
        strcpy(s, "*");        /* fin de la entrada: se trata como "*" */
}

int main(void)   /* CAMBIO: el libro pone int main () */
{
    TipoR r;
    char cod[9];               /* DNI a consultar */
    char pausa;
    int c;                     /* CAMBIO: para descartar el resto de la línea */
    FILE *f;
    f = fopen("Personal.dat", "rb+");     /* si existe, se añade a él */
    if (f == NULL)
    {
        f = fopen("Personal.dat", "wb+"); /* si no, se crea */
        if (f == NULL)
        {
            puts("\nError en la operación de abrir archivo.");
            exit(-1);
        }
        crear(f);
    }
    printf("Indique DNI y * para fin ");
    leeLinea(r.dni, 9);        /* CAMBIO: gets */
    while (strcmp(r.dni, "*") != 0)
    {
        printf("Nombre ");
        leeLinea(r.nombre, 31);
        printf("Departamento ");
        leeLinea(r.dep, 21);
        printf("Salario ");
        if (scanf("%d", &r.sueldo) != 1)
            r.sueldo = 0;
        while ((c = getchar()) != '\n' && c != EOF)   /* CAMBIO: fflush(stdin) */
            ;
        insertar(f, r);
        printf("\nIndique DNI y * para fin ");
        leeLinea(r.dni, 9);
    }
    mostrar(f);
    printf("\nIndique DNI a consultar ");
    leeLinea(cod, 9);
    consulta(f, cod);
    fclose(f);
    pausa = getc(stdin);
    (void)pausa;               /* CAMBIO: evita el aviso de variable no usada */
    return 0;
}
