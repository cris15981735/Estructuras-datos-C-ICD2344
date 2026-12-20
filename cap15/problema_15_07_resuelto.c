/*
 * Problema 15.7 (resuelto) - Capítulo 15, "Problemas básicos"
 * Página 359
 *
 * Enunciado:
 *   Escribir una función que efectúe la búsqueda de una clave en un árbol B
 *   de forma iterativa.
 *
 * Análisis (libro): Se utiliza un puntero auxiliar que, en un principio, se
 *   coloca apuntando a la raíz del árbol. Mientras el valor de dicho
 *   puntero sea distinto de NULL y la clave no haya sido encontrada se
 *   compara la clave buscada con las existentes en la página, de esta forma
 *   o se localiza la clave o se halla la rama por la que debe continuar la
 *   búsqueda y el puntero pasa a apuntar a la nueva página. Se consideran
 *   las claves de tipo entero.
 *
 * CAMBIO: solo se corrige la sangría de las dos últimas llaves (el código
 *   es el del libro).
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

void BuscarEnArbol (Pagina* Raiz, TipoClave ClaveBuscada, int* Encontrada,
                     Pagina** Pag, int* Posic)
{
  *Pag = Raiz;
  *Encontrada = False;
  while (*Pag != NULL && !(*Encontrada))
  {
    if (ClaveBuscada < (*Pag)->Clave[1])
    {
      *Encontrada = False;
      *Posic = 0;
    }
    else
    {
      *Posic = (*Pag)->Cont;
      while ((*Posic > 1) && (ClaveBuscada < (*Pag)->Clave[*Posic]))
         *Posic = *Posic - 1;
      *Encontrada = (ClaveBuscada == (*Pag)->Clave[*Posic]);
    }
    if (!*Encontrada)
      *Pag = (*Pag)->Rama[*Posic];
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
    int Encontrada, Posic;     /* resultado de la búsqueda */
    Pagina* Pag;               /* página donde está la clave */
    int buscar[] = {121, 22, 190, 89, 100, 5};   /* claves a buscar */

    for (i = 0; i < 6; i++)
    {
        BuscarEnArbol(Raiz, buscar[i], &Encontrada, &Pag, &Posic);
        if (Encontrada)
            printf("%d: encontrada en la posición %d de una página de %d claves\n",
                   buscar[i], Posic, Pag->Cont);
        else
            printf("%d: no está\n", buscar[i]);
    }
    return 0;
}
