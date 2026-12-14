/*
 * Problema 10.4 (resuelto) - Capítulo 10, "Problemas resueltos avanzados"
 * Páginas 229-232
 *
 * Enunciado:
 *   Se dispone de un archivo de texto en el que se almacenan en cada línea
 *   números enteros positivos arbitrariamente grandes, que no pueden leerse
 *   directamente utilizando los tipos numéricos predefinidos. Utilizando
 *   estructuras dinámicas calcular la suma de todos los números.
 *
 * Análisis (libro): cada número se guarda en una lista enlazada de dígitos
 * (caracteres) con el dígito de menor peso al comienzo (como una pila: se
 * usa solo AnadeP). DestruyeLista libera una lista; EscribeListaAlReves la
 * escribe recursivamente (de mayor a menor peso); SumarListasDeNumeros suma
 * Sumando a Total dígito a dígito con acarreo, convirtiendo caracteres a
 * números (- 48, el código de '0') y de vuelta (+ 48). El main lee el
 * archivo línea a línea.
 *
 * Correcciones:
 *   - Tras la última línea, while (!feof(f)) aún entra (feof solo se activa
 *     después de un intento de lectura fallido): getc devuelve EOF y el
 *     bucle interno "while (el != '\n')" no termina nunca, añadiendo nodos
 *     hasta agotar la memoria. Se sale si getc devuelve EOF y el bucle
 *     interno también para en EOF.
 * CAMBIO: "void main" pasa a "int main"; el modo "r+t" pasa a "r" (solo se
 *   lee y "t" no es estándar); el, que recibe getc, pasa de char a int para
 *   poder distinguir EOF.
 * AÑADIDO: la declaración de Lista y AnadeP, que el libro omite (pila de
 *   caracteres como en el 10.1); archivo de prueba numeros.dat en esta
 *   carpeta (ejecutar desde cap10/). Suma esperada, calculada aparte:
 *   111111111011111111105.
 */
#include <stdio.h>
#include <stdlib.h>

/* AÑADIDO: declaración omitida por el libro */
typedef struct Lista
{
    char el;                   /* dígito como carácter '0'..'9' */
    struct Lista *sig;         /* dígito de peso siguiente */
} Lista;

/* AÑADIDO: AnadeP del 10.1 para esta lista */
void AnadeP(Lista **P, char e)
{
    Lista *NuevoNodo;
    NuevoNodo = (Lista *)malloc(sizeof(Lista));
    NuevoNodo->el = e;
    NuevoNodo->sig = (*P);
    *P = NuevoNodo;
}

void DestruyeLista(Lista **p)
{
    Lista *Auxiliar;           /* nodo que se libera */
    while (*p != NULL)
    {
        Auxiliar = *p;
        (*p) = (*p)->sig;
        free(Auxiliar);
    }
}

void EscribeListaAlReves(Lista *p)
{   /* escribe la pila al revés recursivamente */
    if (p != NULL)
    {
        EscribeListaAlReves(p->sig);
        printf("%c", p->el);
    }
}

void SumarListasDeNumeros(Lista **Total, Lista *Sumando)
{   /* Total y sumando nunca son vacios */
    int acarreo, el;           /* lo que se lleva y suma de un dígito */
    Lista *Nuevo, *TotalAux, *AntetiorTotal, *s;   /* nodo nuevo, recorrido de Total, su anterior, recorrido de Sumando */
    printf("Total parcial:");
    EscribeListaAlReves(*Total);
    printf("\n'Sumando: \n");
    EscribeListaAlReves(Sumando);
    printf("\n");
    acarreo = 0;
    TotalAux = *Total;
    AntetiorTotal = NULL;
    s = Sumando;
    while ((TotalAux != NULL) && (s != NULL))
    {   /* suma de los dos */
        el = TotalAux->el + s->el + acarreo - 2 * 48;
        TotalAux->el = el % 10 + 48;
        acarreo = el / 10;
        AntetiorTotal = TotalAux;
        TotalAux = TotalAux->sig;
        s = s->sig;
    }
    while (s != NULL)
    {   /* suma de s: el sumando es más largo, se añaden nodos a Total */
        el = s->el - 48 + acarreo;
        Nuevo = (Lista *)malloc(sizeof(Lista));
        Nuevo->el = el % 10 + 48;
        acarreo = el / 10;
        Nuevo->sig = NULL;
        AntetiorTotal->sig = Nuevo;
        AntetiorTotal = Nuevo;
        s = s->sig;
    }
    while (TotalAux != NULL)
    {   /* suma de TotalAux */
        el = acarreo + TotalAux->el - 48;   /* se convierte carácter a número */
        acarreo = el / 10;
        TotalAux->el = el % 10 + 48;
        AntetiorTotal = TotalAux;
        TotalAux = TotalAux->sig;
    }
    if (acarreo == 1)          /* queda acarreo: un dígito más */
    {
        Nuevo = (Lista *)malloc(sizeof(Lista));
        Nuevo->el = '1';
        Nuevo->sig = NULL;
        AntetiorTotal->sig = Nuevo;
    }
    printf("Nuevo Total Parcial: \n");
    EscribeListaAlReves(*Total);
    printf("\n");
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    Lista *Total, *Sumando;
    FILE *f;
    int el;                    /* CAMBIO: char -> int (para EOF) */
    if ((f = fopen("numeros.dat", "r")) == NULL)   /* CAMBIO: "r+t" */
    {
        puts("error de apertura texto");
        exit(1);
    }
    Total = NULL;
    Sumando = NULL;
    if (!feof(f))
    {
        el = getc(f);
        while (el != '\n' && el != EOF)   /* fin de linea (CORRECCIÓN: o de archivo) */
        {
            AnadeP(&Total, el);
            el = getc(f);
        }
        EscribeListaAlReves(Total);
        printf(" primer paso\n");
        while (!feof(f))
        {
            el = getc(f);
            if (el == EOF)     /* CORRECCIÓN: no quedan líneas */
                break;
            while (el != '\n' && el != EOF)   /* fin de linea (CORRECCIÓN: o de archivo) */
            {
                AnadeP(&Sumando, el);
                el = getc(f);
            }
            SumarListasDeNumeros(&Total, Sumando);
            DestruyeLista(&Sumando);
        }
    }
    else
        printf("Fichero de datos vacío");
    fclose(f);
    return 0;
}
