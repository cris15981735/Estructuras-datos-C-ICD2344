/*
 * Problema 15.12 (resuelto) - Capítulo 15, "Problemas avanzados"
 * Páginas 362-365
 *
 * Enunciado:
 *   Implementar las operaciones primitivas para el manejo de un árbol B y
 *   un programa principal que las utilice.
 *
 * Análisis (del libro): es una codificación de la teoría anteriormente
 *   expuesta. Se considera que las claves son de tipo entero.
 *
 * RECONSTRUIDA: el libro solo imprime las declaraciones, los prototipos, main y
 *   Menu; "la implementación de las funciones del árbol B se encuentran en
 *   la página Web del libro" (página 362). Las funciones marcadas
 *   RECONSTRUIDA no son del libro: se escribieron siguiendo el pseudocódigo
 *   de los problemas 15.5 (inserción) y 15.6 (borrado) y la búsqueda del
 *   15.7, con los mismos nombres y parámetros de los prototipos del libro.
 *
 * CAMBIO: "int main ()" -> "int main(void)"; comentarios // -> / * * /;
 *   se comprueba el valor de retorno de scanf para no quedar en un bucle
 *   infinito si la entrada termina o no es un número.
 *
 * AÑADIDO (no está en el libro): pruebas hechas con estas funciones:
 *   insertando 190 57 89 90 121 170 35 48 91 22 126 132 80 se obtiene el
 *   árbol del problema 15.3; borrando después 91 y 48 se obtiene el del
 *   15.4; también reproducen las trazas de 15.1 y 15.2. Además se hicieron
 *   300 secuencias aleatorias de inserciones y borrados comprobando que
 *   todas las hojas quedan al mismo nivel, que ninguna página (salvo la
 *   raíz) tiene menos de m/2 claves y que las claves quedan ordenadas.
 *
 * Compilar: gcc -std=c11 -Wall -Wextra -pedantic problema_15_12_resuelto.c
 */

#include <stdio.h>
#include <stdlib.h>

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

/* Procedimiento auxiliar del programa principal */

void Menu(int* Opcion);

/* Primitivas para el manejo del árbol */

void Inicializar(Pagina** Raiz);
int Arbolvacio(Pagina* Raiz);
void BuscarEnArbol (Pagina* Raiz, TipoClave ClaveBuscada, int* Encontrada,
                    Pagina** PunteroAPaginaConClave, int* Posicion);
void BuscarEnPagina (Pagina* A, TipoClave ClaveBuscada, int * Encontrada,
                     int* Posicion);
void Insertar(Pagina** Raiz, TipoClave ClaveAInsertar);
void BuscarClavePropagarDivision(Pagina* A, TipoClave Cl, int* SubirClave,
                       TipoClave* ClaveASubir, Pagina** NuevaRamaDer);
void InsertarEnPagina(Pagina* A, TipoClave ClaveAInsertar,
                      Pagina* RamaDer, int Posicion);
void DividirPagina(Pagina* A, TipoClave Clave, Pagina* RamaD, int Posicion,
                   TipoClave* ClaveASubir, Pagina** NuevaRamaDer);
void Borrar (Pagina** Raiz, TipoClave ClaveABorrar);
void BuscarClavePropagarFusion(Pagina* A, TipoClave Cl, int* Encontrada);
TipoClave Menor(Pagina* A);
void Arreglar(Pagina* A, int P);
void Quitar(Pagina* A, int Posicion);
void Combina(Pagina* A, int P);
void MoverADrcha(Pagina* A, int P);
void MoverAIzqda(Pagina* A, int P);
void Inorden(Pagina* Raiz);

/* Programa principal */

int main(void)                  /* CAMBIO: int main () */
{
    Pagina* Raiz, * A;          /* raíz del árbol; página donde está una clave */
    TipoClave Cl;               /* clave leída */
    int Opcion, P, Esta;        /* opción del menú; posición; si la clave está */
    int ch;                     /* carácter leído (int para poder comparar con EOF) */

    Inicializar(&Raiz);
    do
    {
        Menu(&Opcion);
        switch (Opcion)
        {
        case 1:
            printf("\nIndique la clave a insertar: ");
            if (scanf("%d", &Cl) != 1)   /* CAMBIO: se comprueba scanf */
            {
                Opcion = 4;
                break;
            }
            Esta = False;
            BuscarEnArbol(Raiz, Cl, &Esta, &A, &P);
            if (!Esta)
                Insertar(&Raiz, Cl);
            else
                printf("La clave ya está");
            break;
        case 2:
            printf("\nIndique la clave a eliminar: ");
            if (scanf("%d", &Cl) != 1)   /* CAMBIO: se comprueba scanf */
            {
                Opcion = 4;
                break;
            }
            Borrar(&Raiz, Cl);
            break;
        case 3:
            Inorden(Raiz);
            break;
        }
        printf("\nPulse una tecla para continuar\n");
        ch = getchar();
        if (ch != EOF)
            putchar(ch);
    } while (Opcion != 4);
    printf("FIN");
    ch = getchar();
    return 0;
}

void Menu(int* Opcion)
{
    printf("\n1. Insertar una clave\n");
    printf("2. Eliminar una clave\n");
    printf("3. Listar\n");
    printf("4. Fin\n\n");
    do
    {
        printf("Opción ?: ");
        if (scanf("%d", Opcion) != 1)   /* CAMBIO: fin de entrada -> Fin */
        {
            *Opcion = 4;
            return;
        }
    } while ((*Opcion < 1) || *Opcion > 4);
}

/* ===== RECONSTRUIDA (el código original está en la web) ===== */

/* Deja el árbol vacío. */
void Inicializar(Pagina** Raiz)
{
    *Raiz = NULL;
}

/* Devuelve 1 si el árbol está vacío. */
int Arbolvacio(Pagina* Raiz)
{
    return Raiz == NULL;
}

/* Busca ClaveBuscada en todo el árbol; si está devuelve la página y la
   posición donde se encuentra (versión iterativa del problema 15.7). */
void BuscarEnArbol(Pagina* Raiz, TipoClave ClaveBuscada, int* Encontrada,
                   Pagina** PunteroAPaginaConClave, int* Posicion)
{
    *PunteroAPaginaConClave = Raiz;
    *Encontrada = False;
    while (*PunteroAPaginaConClave != NULL && !*Encontrada)
    {
        BuscarEnPagina(*PunteroAPaginaConClave, ClaveBuscada, Encontrada,
                       Posicion);
        if (!*Encontrada)
            *PunteroAPaginaConClave = (*PunteroAPaginaConClave)->Rama[*Posicion];
    }
}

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

/* Devuelve la menor clave del subárbol A (la más a la izquierda). */
TipoClave Menor(Pagina* A)
{
    while (A->Rama[0] != NULL)
        A = A->Rama[0];
    return A->Clave[1];
}

/* Quita de la página A la clave de la posición Posicion. */
void Quitar(Pagina* A, int Posicion)
{
    int i;   /* índice para desplazar claves y ramas a la izquierda */
    for (i = Posicion + 1; i <= A->Cont; i++)
    {
        A->Clave[i - 1] = A->Clave[i];
        A->Rama[i - 1] = A->Rama[i];
    }
    A->Cont--;
}

/* Pasa una clave del hermano izquierdo A->Rama[P-1] a A->Rama[P]
   a través de la clave P del padre. */
void MoverADrcha(Pagina* A, int P)
{
    int i;
    Pagina* Q = A->Rama[P];       /* página que tiene pocas claves */
    Pagina* L = A->Rama[P - 1];   /* hermano izquierdo que cede */

    for (i = Q->Cont; i >= 1; i--)
    {
        Q->Clave[i + 1] = Q->Clave[i];
        Q->Rama[i + 1] = Q->Rama[i];
    }
    Q->Rama[1] = Q->Rama[0];
    Q->Cont++;
    Q->Clave[1] = A->Clave[P];
    A->Clave[P] = L->Clave[L->Cont];
    Q->Rama[0] = L->Rama[L->Cont];
    L->Cont--;
}

/* Pasa una clave del hermano derecho A->Rama[P] a A->Rama[P-1]
   a través de la clave P del padre. */
void MoverAIzqda(Pagina* A, int P)
{
    int i;
    Pagina* L = A->Rama[P - 1];   /* página que tiene pocas claves */
    Pagina* R = A->Rama[P];       /* hermano derecho que cede */

    L->Cont++;
    L->Clave[L->Cont] = A->Clave[P];
    L->Rama[L->Cont] = R->Rama[0];
    A->Clave[P] = R->Clave[1];
    R->Rama[0] = R->Rama[1];
    R->Cont--;
    for (i = 1; i <= R->Cont; i++)
    {
        R->Clave[i] = R->Clave[i + 1];
        R->Rama[i] = R->Rama[i + 1];
    }
}

/* Fusiona A->Rama[P] con su hermano izquierdo A->Rama[P-1], bajando la
   clave P del padre, y libera la página derecha. */
void Combina(Pagina* A, int P)
{
    int i;
    Pagina* Q = A->Rama[P];       /* página derecha, se libera */
    Pagina* L = A->Rama[P - 1];   /* página izquierda, recibe todo */

    L->Cont++;
    L->Clave[L->Cont] = A->Clave[P];
    L->Rama[L->Cont] = Q->Rama[0];
    for (i = 1; i <= Q->Cont; i++)
    {
        L->Cont++;
        L->Clave[L->Cont] = Q->Clave[i];
        L->Rama[L->Cont] = Q->Rama[i];
    }
    for (i = P; i < A->Cont; i++)
    {
        A->Clave[i] = A->Clave[i + 1];
        A->Rama[i] = A->Rama[i + 1];
    }
    A->Cont--;
    free(Q);
}

/* A->Rama[P] tiene menos claves que el mínimo: pide una al hermano
   izquierdo o al derecho, o fusiona si ninguno puede ceder. */
void Arreglar(Pagina* A, int P)
{
    if (P > 0)
    {
        if (A->Rama[P - 1]->Cont > m / 2)
            MoverADrcha(A, P);
        else
            Combina(A, P);
    }
    else
    {
        if (A->Rama[1]->Cont > m / 2)
            MoverAIzqda(A, 1);
        else
            Combina(A, 1);
    }
}

/* Busca Cl, la elimina y arregla las páginas que queden con pocas
   claves al volver de la recursión (pseudocódigo del problema 15.6). */
void BuscarClavePropagarFusion(Pagina* A, TipoClave Cl, int* Encontrada)
{
    int P;                /* posición de la clave o rama a seguir */
    TipoClave Sucesora;   /* clave que sigue en valor a la borrada */

    if (A == NULL)
        *Encontrada = False;
    else
    {
        BuscarEnPagina(A, Cl, Encontrada, &P);
        if (*Encontrada)
        {
            if (A->Rama[P - 1] == NULL)   /* está en una hoja */
                Quitar(A, P);
            else
            {
                Sucesora = Menor(A->Rama[P]);
                A->Clave[P] = Sucesora;
                BuscarClavePropagarFusion(A->Rama[P], Sucesora, Encontrada);
            }
        }
        else
            BuscarClavePropagarFusion(A->Rama[P], Cl, Encontrada);
        if (A->Rama[P] != NULL && A->Rama[P]->Cont < m / 2)
            Arreglar(A, P);
    }
}

/* Borra ClaveABorrar; si la raíz queda vacía la sustituye por su rama 0. */
void Borrar(Pagina** Raiz, TipoClave ClaveABorrar)
{
    int Encontrada;   /* True si la clave estaba en el árbol */
    Pagina* Auxi;     /* antigua raíz que se libera */

    BuscarClavePropagarFusion(*Raiz, ClaveABorrar, &Encontrada);
    if (!Encontrada)
        printf("La clave %d no está\n", ClaveABorrar);
    else if ((*Raiz)->Cont == 0)
    {
        Auxi = *Raiz;
        *Raiz = (*Raiz)->Rama[0];
        free(Auxi);
    }
}

/* Escribe las claves en orden creciente. */
void Inorden(Pagina* Raiz)
{
    int i;
    if (Raiz != NULL)
    {
        Inorden(Raiz->Rama[0]);
        for (i = 1; i <= Raiz->Cont; i++)
        {
            printf("%d ", Raiz->Clave[i]);
            Inorden(Raiz->Rama[i]);
        }
    }
}
