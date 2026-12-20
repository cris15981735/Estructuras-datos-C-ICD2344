/*
 * Problema 15.8 (resuelto) - Capítulo 15, "Problemas básicos"
 * Páginas 359-360
 *
 * Enunciado:
 *   Escribir un módulo de programa que reciba como parámetro un árbol B y
 *   muestre sus claves en Preorden.
 *
 * Análisis (libro): El recorrido se implementa de forma similar al de su
 *   mismo tipo en un árbol binario. Se usa un bucle para acceder a las
 *   claves de un nodo, cada clave divide a sus descendientes a la forma de
 *   árbol binario.
 *
 * AÑADIDO: DEPENDENCIA con los tipos y la inserción para construir un árbol
 *   de prueba, y main de prueba.
 */
#include <stdio.h>
#include <stdlib.h>

/* DEPENDENCIA: tipos y funciones de inserción del árbol B (problema 15.12,
   implementación reconstruida, ver RECONSTRUIDA en problema_15_12_resuelto.c). */
#define mr 5 /* Orden del árbol */
/* En un árbol B de orden mr, el número de ramas de una página es uno
   más que el de sus claves */
#define m 4  /* Número máximo de claves en un nodo */
#define True 1
#define False 0

typedef int TipoClave;

typedef struct pagina
{
    int Cont;                  /* número de claves ocupadas de la página */
    TipoClave Clave[mr];       /* claves, se usan de la 1 a la m */
    struct pagina* Rama[mr];   /* punteros a los hijos, de la 0 a la m */
} Pagina;

/* Busca ClaveBuscada en la página A: si está, Encontrada vale True y
   Posicion es su índice; si no, Posicion es la rama por donde seguir. */
void BuscarEnPagina(Pagina* A, TipoClave ClaveBuscada, int* Encontrada,
                    int* Posicion)
{
    if (ClaveBuscada < A->Clave[1])
    {
        *Encontrada = False;
        *Posicion = 0;
    }
    else
    {
        *Posicion = A->Cont;
        while (*Posicion > 1 && ClaveBuscada < A->Clave[*Posicion])
            *Posicion = *Posicion - 1;
        *Encontrada = (ClaveBuscada == A->Clave[*Posicion]);
    }
}

/* Inserta ClaveAInsertar y su rama derecha RamaDer a la derecha de la
   posición Posicion de la página A (que tiene sitio). */
void InsertarEnPagina(Pagina* A, TipoClave ClaveAInsertar, Pagina* RamaDer,
                      int Posicion)
{
    int i;   /* índice para desplazar claves y ramas a la derecha */
    for (i = A->Cont; i >= Posicion + 1; i--)
    {
        A->Clave[i + 1] = A->Clave[i];
        A->Rama[i + 1] = A->Rama[i];
    }
    A->Clave[Posicion + 1] = ClaveAInsertar;
    A->Rama[Posicion + 1] = RamaDer;
    A->Cont++;
}

/* Divide la página llena A en dos, inserta Clave/RamaD en la mitad que
   corresponde y devuelve la clave mediana (ClaveASubir) y la nueva
   página derecha (NuevaRamaDer). */
void DividirPagina(Pagina* A, TipoClave Clave, Pagina* RamaD, int Posicion,
                   TipoClave* ClaveASubir, Pagina** NuevaRamaDer)
{
    int i;        /* índice para trasladar claves y ramas */
    int Posmda;   /* claves que se quedan en la página izquierda */

    if (Posicion <= m / 2)
        Posmda = m / 2;
    else
        Posmda = m / 2 + 1;
    *NuevaRamaDer = malloc(sizeof(Pagina));
    if (*NuevaRamaDer == NULL)
    {
        printf("Sin memoria\n");
        exit(1);
    }
    for (i = Posmda + 1; i <= m; i++)
    {
        (*NuevaRamaDer)->Clave[i - Posmda] = A->Clave[i];
        (*NuevaRamaDer)->Rama[i - Posmda] = A->Rama[i];
    }
    (*NuevaRamaDer)->Cont = m - Posmda;
    A->Cont = Posmda;
    if (Posicion <= m / 2)
        InsertarEnPagina(A, Clave, RamaD, Posicion);
    else
        InsertarEnPagina(*NuevaRamaDer, Clave, RamaD, Posicion - Posmda);
    /* la clave más a la derecha de la página izquierda sube al padre */
    *ClaveASubir = A->Clave[A->Cont];
    (*NuevaRamaDer)->Rama[0] = A->Rama[A->Cont];
    A->Cont--;
}

/* Baja recursivamente hasta la hoja donde debe ir Cl y, al volver,
   inserta o divide páginas (pseudocódigo del problema 15.5). */
void BuscarClavePropagarDivision(Pagina* A, TipoClave Cl, int* SubirClave,
                                 TipoClave* ClaveASubir, Pagina** NuevaRamaDer)
{
    int P;            /* rama por la que se continúa la búsqueda */
    int Encontrada;   /* si la clave ya existe no se inserta */

    if (A == NULL)
    {
        *SubirClave = True;
        *ClaveASubir = Cl;
        *NuevaRamaDer = NULL;
    }
    else
    {
        BuscarEnPagina(A, Cl, &Encontrada, &P);
        if (Encontrada)
        {
            printf("La clave %d ya está\n", Cl);
            *SubirClave = False;
        }
        else
        {
            BuscarClavePropagarDivision(A->Rama[P], Cl, SubirClave,
                                        ClaveASubir, NuevaRamaDer);
            if (*SubirClave)
            {
                if (A->Cont < m)
                {
                    InsertarEnPagina(A, *ClaveASubir, *NuevaRamaDer, P);
                    *SubirClave = False;
                }
                else
                    DividirPagina(A, *ClaveASubir, *NuevaRamaDer, P,
                                  ClaveASubir, NuevaRamaDer);
            }
        }
    }
}

/* Inserta ClaveAInsertar; si la raíz se divide crea una nueva raíz. */
void Insertar(Pagina** Raiz, TipoClave ClaveAInsertar)
{
    int SubirClave;           /* True si sube una clave a la raíz */
    TipoClave ClaveASubir;    /* clave que sube */
    Pagina* NuevaRamaDer;     /* rama derecha de la clave que sube */
    Pagina* Nueva;            /* nueva raíz */

    BuscarClavePropagarDivision(*Raiz, ClaveAInsertar, &SubirClave,
                                &ClaveASubir, &NuevaRamaDer);
    if (SubirClave)
    {
        Nueva = malloc(sizeof(Pagina));
        if (Nueva == NULL)
        {
            printf("Sin memoria\n");
            exit(1);
        }
        Nueva->Cont = 1;
        Nueva->Clave[1] = ClaveASubir;
        Nueva->Rama[1] = NuevaRamaDer;
        Nueva->Rama[0] = *Raiz;
        *Raiz = Nueva;
    }
}
/* FIN DEPENDENCIA */

void Preorden(Pagina* Raiz)

{
    int j;

    if (Raiz != NULL)
    {
      for (j = 1; j <= Raiz->Cont; j++)
      {
        printf("%d ",Raiz->Clave[j]);
        Preorden(Raiz->Rama[j-1]);
      }
      Preorden(Raiz->Rama[Raiz->Cont]);
    }
}

/* AÑADIDO: claves del problema 15.3; el árbol resultante es
   [48 90 126]{[22 35] [57 80 89] [91 121] [132 170 190]} */
static const int claves[] = {190, 57, 89, 90, 121, 170, 35, 48, 91, 22, 126, 132, 80};

/* AÑADIDO: main de prueba */
int main(void)
{
    Pagina* Raiz = NULL;   /* raíz del árbol B */
    int i;                 /* índice de claves[] */

    for (i = 0; i < (int)(sizeof claves / sizeof claves[0]); i++)
        Insertar(&Raiz, claves[i]);
    printf("Preorden: ");
    Preorden(Raiz);
    printf("\n");
    return 0;
}
