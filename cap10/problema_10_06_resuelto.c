/*
 * Problema 10.6 (resuelto) - Capítulo 10, "Problemas resueltos avanzados"
 * Páginas 234-237
 *
 * Enunciado:
 *   Escribir un algoritmo que resuelva recursivamente e iterativamente el
 *   siguiente problema: se da un objetivo Objetivo y una colección de pesos
 *   p1 ,p2,... pn de enteros positivos. Se pide determinar si existe una
 *   selección de pesos que totalice exactamente el objetivo Ob. Por ejemplo
 *   si Ob=12 y los pesos son 7,5,4,1 se puede elegir el primero, el tercero
 *   y el cuarto, ya que su suma es 7+4+1 =10
 *
 * OBSERVACIÓN: el ejemplo del enunciado no cuadra (7+4+1 = 12, no 10; o
 *   bien Ob = 10 y la selección es otra). El código usa Ob = 10 y los pesos
 *   7, 5, 4, 4, 1. Se transcribe el enunciado tal cual.
 *
 * Análisis (libro):
 *   MochilaExacta (recursiva): cada llamada incrementa i; termina con
 *   éxito si Objetivo = 0 y con fallo si Objetivo < 0 o i = n. Prueba dos
 *   posibilidades para el peso i: incluirlo (Objetivo - pesos[i]) o
 *   excluirlo (Objetivo igual). Escribe los pesos incluidos al volver.
 *   MochilaExacta_N_R (iterativa): i y Objetivo se manejan como globales
 *   (i sube al "llamar" y baja al "volver"); la dirección de retorno se
 *   guarda en una pila con un estado: Ninguno (llamada desde fuera),
 *   Incluido (viene de la inclusión) o Excluido (viene de la exclusión). De
 *   Ninguno a Incluido se resta Pesos[i]; de Incluido a Excluido se suma.
 *
 * Correcciones:
 *   - "lemento e, e1;" es una errata de "elemento" (no compila).
 *   - "Estados estado;" y "typedef elemento TipoDato;" son C++: se usa
 *     typedef para enum Estados y struct elemento.
 * CAMBIO: "void main" pasa a "int main"; "else ;" (vacío) pasa a
 *   "else { }" para evitar el aviso de cuerpo vacío.
 * OBSERVACIÓN: en main, la variable Solucion que se consulta tras
 *   MochilaExacta_N_R es la de main, que esa función no modifica (tiene su
 *   propia Solucion local): el mensaje "se encontró solución" nunca sale.
 *   Se conserva. La versión iterativa sí escribe los pesos elegidos.
 * AÑADIDO: la pila es la del 10.1 con elementos TipoDato (el libro solo da
 *   la declaración del tipo).
 */
#include <stdio.h>
#include <stdlib.h>
#define n 5                    /* número de pesos */

typedef enum Estados {Ninguno, Incluido, Excluido} Estados;   /* CORRECCIÓN: typedef */
typedef struct elemento
{
    Estados estado;            /* de dónde viene la "llamada" */
} elemento;
typedef elemento TipoDato;

/* DEPENDENCIA: pila del problema 10.1 con elementos TipoDato */
typedef TipoDato TipoElemento;
typedef struct UnNodo
{
    TipoElemento e;            /* dato */
    struct UnNodo *sig;        /* nodo de debajo */
} Nodo;
typedef Nodo Pila;             /* la pila es un puntero a su cima */

int EsVaciaP(Pila *P)
{
    return P == NULL;
}

void VaciaP(Pila **P)
{
    *P = NULL;
}

/* Añade e en la cima (primer nodo de la lista) */
void AnadeP(Pila **P, TipoElemento e)
{
    Nodo *NuevoNodo;
    NuevoNodo = (Nodo *)malloc(sizeof(Nodo));
    NuevoNodo->e = e;
    NuevoNodo->sig = (*P);
    *P = NuevoNodo;
}

/* Devuelve la cima sin quitarla */
TipoElemento PrimeroP(Pila *P)
{
    TipoElemento Aux;
    if (EsVaciaP(P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    Aux = P->e;
    return Aux;
}

/* Quita la cima */
void BorrarP(Pila **P)
{
    Pila *NuevoNodo;           /* nodo que se libera */
    if (EsVaciaP(*P))
    {
        puts("Se intenta sacar un elemento en pila vacía");
        exit(1);
    }
    NuevoNodo = (*P);
    (*P) = NuevoNodo->sig;
    free(NuevoNodo);
}
/* FIN DEPENDENCIA */

int Pesos[n], OabjetivoAalcanzar;   /* pesos y objetivo (globales) */

void Inicializa(void)
{
    Pesos[0] = 7; Pesos[1] = 5; Pesos[2] = 4; Pesos[3] = 4; Pesos[4] = 1;
    OabjetivoAalcanzar = 10;
}

void MochilaExacta(int OabjetivoAalcanzar, int i, int *Solucion)
{
    int Encontrado, Posibilidad;   /* solución hallada; 1 incluir, 2 excluir */
    /* Se termina con éxito si Objetivo=0 o bien con fallo si Objetivo<0 o bien i=n */
    if ((OabjetivoAalcanzar <= 0) || (i == n))
    {
        if (OabjetivoAalcanzar == 0)   /* solución */
            *Solucion = 1;
        else
        {
        }   /* no hacer nada porque Objetivo<0 o bien i=n (CAMBIO: else vacío) */
    }
    else
    {
        Posibilidad = 0;
        Encontrado = 0;
        do
        {
            Posibilidad++;
            switch (Posibilidad)
            {
            case 1: /* Inclusión */
                MochilaExacta(OabjetivoAalcanzar - Pesos[i], i + 1, &Encontrado);
                if (Encontrado)
                    printf("%d ", Pesos[i]);   /* se ha incluido y se tiene solución */
                break;
            case 2: /* exclusión */
                MochilaExacta(OabjetivoAalcanzar, i + 1, &Encontrado);
                /* aunque Encontrado sea verdadero, no hace falta hacer nada */
            }
        } while (!((Posibilidad == 2) || Encontrado));
        *Solucion = Encontrado;
    }
}

void MochilaExacta_N_R(int OabjetivoAalcanzar)
{
    int i, Solucion;           /* peso que se prueba; 1 si ya hay solución */
    Pila *P;
    elemento e, e1;            /* CORRECCIÓN: el libro pone "lemento" */
    i = 0;
    Solucion = 0;
    e.estado = Ninguno;
    VaciaP(&P);
    AnadeP(&P, e);             /* Asigna el valor inicial a la pila P considerando Pesos[0] */
    while (!EsVaciaP(P))
    {
        e = PrimeroP(P);
        BorrarP(&P);
        if (Solucion)          /* si se tiene ya una solución entonces escribirla */
        {
            if (e.estado == Incluido)
                printf("%d \n", Pesos[i]);   /* solo se escribe algo si está incluido */
            i--;               /* retrocede */
        }
        else if (((OabjetivoAalcanzar <= 0) && (e.estado == Ninguno)) || (i == n))
        {   /* caso trivial */
            if (OabjetivoAalcanzar == 0)
                Solucion = 1;  /* siempre se obtiene solución */
            i--;               /* el i no se ha probado. Se retrocede en la recursividad */
        }
        else                   /* no hay decisión se considera el estado del candidato actual */
            switch (e.estado)
            {
            case Ninguno:      /* Primero se incluye: avance de la recursividad */
                OabjetivoAalcanzar -= Pesos[i];
                i++;
                e1.estado = Incluido;
                AnadeP(&P, e1);
                e1.estado = Ninguno;
                AnadeP(&P, e1);   /* se va al comienzo */
                break;
            case Incluido:     /* Ahora se excluye: avance de la recursividad */
                /* se retrocede i--; en opción else de q */
                OabjetivoAalcanzar += Pesos[i];   /* como se quitó hay que sumarlo */
                i++;
                e1.estado = Excluido;
                AnadeP(&P, e1);
                e1.estado = Ninguno;
                AnadeP(&P, e1);
                break;
            case Excluido:
                /* la elección actual no dio resultado se ha terminado la recursividad */
                i--;
            }
    }
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    int Solucion;
    Inicializa();
    MochilaExacta(OabjetivoAalcanzar, 0, &Solucion);
    if (Solucion)
        printf("Solución dada para Objetivo = %d \n", OabjetivoAalcanzar);
    Solucion = 0;
    OabjetivoAalcanzar = 10;
    MochilaExacta_N_R(OabjetivoAalcanzar);
    if (Solucion)
        printf(" se encontró solución");
    return 0;
}
