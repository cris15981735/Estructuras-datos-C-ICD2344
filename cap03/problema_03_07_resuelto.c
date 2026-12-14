/*
 * Problema 3.7 (resuelto) - Capítulo 3, "Problemas resueltos"
 * Páginas 44-45
 *
 * Enunciado:
 *   Realizar un programa C que permita leer y escribir la información de un
 *   empleado que contenga su nombre dirección, código postal, salario neto y
 *   fecha de nacimiento.
 *
 * Cambios de portabilidad respecto al libro:
 *   - void main() -> int main(void).
 *   - gets() (eliminada en C11) -> fgets() + quitar el '\n' final.
 * Correcciones (el código del libro no es correcto en C estándar):
 *   - Formatos de scanf/printf que no coinciden con el tipo: long -> %ld,
 *     double -> %lf al leer y %f al escribir, unsigned -> %u.
 *   - La línea de guiones usaba caracteres tipográficos; se usan '-'.
 * OBSERVACIÓN: muestra() del libro imprime la dirección con la etiqueta
 *   "Nombre:" y nunca imprime el nombre. Se conserva tal cual.
 * Los nombres de campo Direccin_de_Emleado se conservan como en el libro.
 */
#include <stdio.h>
#include <string.h>   /* strcspn, para quitar el '\n' que deja fgets */

struct fecha
{
    unsigned int dia, mes, anyo;
};

struct Info_Direccion
{
    char Direccion[60];
    long int cod_postal;
};

struct Info_Empleado
{
    char Nombre_de_Empleado[30];
    struct Info_Direccion Direccin_de_Emleado;   /* nombre tal cual en el libro */
    double SalarioNeto;
    struct fecha fec;
};

void entrada(struct Info_Empleado *p);
void muestra(struct Info_Empleado p);

/* AÑADIDO: lee una línea en s (tamaño tam) y quita el salto de línea. */
static void leeLinea(char *s, int tam)
{
    if (fgets(s, tam, stdin) != NULL)
        s[strcspn(s, "\n")] = '\0';
    else
        s[0] = '\0';
}

int main(void)   /* CAMBIO: antes void main() */
{
    struct Info_Empleado p;   /* datos del empleado */
    entrada(&p);   /* se pasa la dirección para que entrada pueda modificar p */
    muestra(p);    /* se pasa por valor: muestra solo lee */
    return 0;
}

/* Lee todos los campos. p es puntero, por eso se usa -> para los campos. */
void entrada(struct Info_Empleado *p)
{
    printf("\nIntroduzca su nombre: ");
    leeLinea(p->Nombre_de_Empleado, sizeof p->Nombre_de_Empleado);        /* CAMBIO: gets */
    printf("\n direccion: ");
    leeLinea(p->Direccin_de_Emleado.Direccion,
             sizeof p->Direccin_de_Emleado.Direccion);                    /* CAMBIO: gets */
    printf("\n codigo postgal: ");
    scanf("%ld", &p->Direccin_de_Emleado.cod_postal);   /* CORRECCIÓN: %d -> %ld */
    printf("Introduzca su salario: ");
    scanf("%lf", &p->SalarioNeto);                       /* CORRECCIÓN: %d -> %lf */
    printf("Introduzca su fecha de nacimiento: ");
    scanf("%u %u %u", &p->fec.dia, &p->fec.mes, &p->fec.anyo); /* CORRECCIÓN: %d -> %u */
}

/* Escribe los datos. p es una copia, por eso se usa . para los campos. */
void muestra(struct Info_Empleado p)
{
    puts("\n\n\tDatos de un empleado");
    puts("\n\n\t--------------------");   /* CORRECCIÓN: guiones tipográficos */
    printf("Nombre: %s \n", p.Direccin_de_Emleado.Direccion);  /* ver OBSERVACIÓN */
    printf("%ld\n", p.Direccin_de_Emleado.cod_postal);       /* CORRECCIÓN: %d -> %ld */
    printf("%f\n", p.SalarioNeto);                           /* CORRECCIÓN: %d -> %f */
    printf("fecha de nacimiento: %u-%u-%u\n",
           p.fec.dia, p.fec.mes, p.fec.anyo);                /* CORRECCIÓN: %d -> %u */
}
