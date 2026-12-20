/*
 * Problema 15.11 (resuelto) - Capítulo 15, "Problemas básicos"
 * Páginas 361-362
 *
 * Enunciado:
 *   Escribir un procedimiento que dibuje en pantalla un árbol B.
 *
 * Análisis (libro): Para dibujar un árbol B (pequeño) en pantalla basta con
 *   introducir un parámetro que indique la distancia relativa a la que
 *   aparecerá cada nodo del árbol del margen izquierdo de la pantalla. De
 *   esta forma si se realizan llamadas recursivas aumentando en una unidad
 *   el valor del parámetro, se tendrán determinados los desplazamientos de
 *   los hijos de un nodo. Será necesario escribir la mitad de los hijos
 *   antes que la raíz, después escribir las claves almacenadas en ella
 *   dando un salto de línea y terminar presentando el resto de los hijos
 *   del nodo.
 *
 * CAMBIO: el nombre Escribeárbol lleva una tilde; se renombra a
 *   EscribeArbol (identificadores no ASCII no son portables). Comentario //
 *   pasado a / * * /.
 *
 * CORRECCIÓN: en el for falta la variable: "for (I = A->Cont; I >= 1; --)"
 *   no compila; se pone "I--".
 *
 * AÑADIDO: DEPENDENCIA con los tipos y la inserción para construir el
 *   árbol, y main de prueba.
 *
 * Ejecución (libro, figura de la página 362), una clave por línea; una
 *   flecha "Raíz" señala al 32:
 *             90
 *             82
 *         72
 *             58
 *             54
 *         50
 *             46
 *             40
 *     32
 *             31
 *             30
 *         19
 *             12
 *             10
 *          8
 *              7
 *              4
 *
 * AÑADIDO: la ejecución de este programa escribe las mismas claves, en el
 *    mismo orden y con la misma sangría por niveles (una clave por línea).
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

void EscribeArbol(Pagina* A, int H)   /* CAMBIO: Escribeárbol */
{
  int I, J;
  if (A != NULL)
  {
    EscribeArbol(A->Rama[A->Cont], H+1);
    for (I = A->Cont; I >= 1; I--)    /* CORRECCIÓN: "--" -> "I--" */
        {
            for (J = 1; J<= H; J++)
              printf("    ");
                /* desplazamiento que se estima para el valor relativo H */
            printf("%4d\n",A->Clave[I]);
            EscribeArbol(A->Rama[I-1], H+1);
        }
    }
}

/* AÑADIDO: claves del árbol de la ejecución del libro (página 362), en un
   orden de inserción que produce exactamente ese árbol:
   [32]{[8 19]{[4 7] [10 12] [30 31]} [50 72]{[40 46] [54 58] [82 90]}} */
static const int claves[] = {40, 82, 54, 30, 50, 72, 46, 31, 32, 19, 12, 90,
                             4, 58, 8, 10, 7};

/* AÑADIDO: main de prueba */
int main(void)
{
    Pagina* Raiz = NULL;   /* raíz del árbol B */
    int i;                 /* índice de claves[] */

    for (i = 0; i < (int)(sizeof claves / sizeof claves[0]); i++)
        Insertar(&Raiz, claves[i]);
    EscribeArbol(Raiz, 0);
    return 0;
}
