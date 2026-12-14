/*
 * Problema 13.14 (resuelto) - Capítulo 13, "Problemas avanzados"
 * Páginas 306-316
 *
 * Enunciado:
 *   Codificar de forma iterativa los procedimientos y funciones necesarios
 *   para manipular un árbol binario de búsqueda.
 *
 * Análisis (libro): las operaciones se hacen con bucles. Los recorridos
 * preorden y postorden usan pilas de árboles auxiliares y el recorrido por
 * niveles una cola de árboles.
 *   - Postorden con dos pilas, vuelta y pila: pactual empieza en la raíz y
 *     recorre la rama derecha de cada nodo; los hijos izquierdos se
 *     guardan en pila y todos los nodos visitados en vuelta. Cuando pactual
 *     no puede seguir se desapila de pila. Al final se vacía vuelta, que da
 *     el postorden. Con el árbol del ejemplo (18; 8, 27; 4, 12, 20, 32;
 *     1, 6, 10, 15) pactual visita 18, 27, 32, 20, 8, 12, 15, 10, 4, 6, 1
 *     y el resultado es 1, 6, 4, 10, 15, 12, 8, 20, 32, 27, 18.
 *   - Preorden con una pila donde se guardan los hijos derechos: 18, 8, 4,
 *     1, 6, 12, 10, 15, 27, 20, 32.
 *   - Por niveles: con una cola (explicado en la teoría del capítulo).
 * Las figuras de las dos pilas no se transcriben.
 *
 * Correcciones:
 *   - construir, apilarpa y ponerca reservan sizeof(arbol*), sizeof(pilas*)
 *     y sizeof(nodoc*): el tamaño de un puntero, menor que el del nodo, y
 *     se escribe fuera de la memoria reservada. Debe ser sizeof(arbol),
 *     sizeof(pilas) y sizeof(nodoc).
 *   - eliminar hace "free(a)" (libera la dirección de un campo, no un nodo)
 *     cuando el nodo no tiene hijo derecho; debe ser free(auxi).
 *   - buscar comprueba "! encontrado" (el puntero, que nunca es NULL) en
 *     vez de "! *encontrado": el bucle no se ejecuta nunca y no encuentra
 *     nada. (El main del libro no llama a buscar.)
 * CAMBIO: getch() (conio.h, no estándar) pasa a getchar() y pausa se
 *   marca como usada; se añaden llaves a los if anidados de insertar y
 *   borrar (mismo significado; evitan el aviso de "else" ambiguo);
 *   "int main()" pasa a "int main(void)"; se comprueba lo que devuelve
 *   scanf (fin de entrada = 0).
 * Ejecución del libro (datos 18 8 27 4 12 20 32 1 6 10 15 0): comprobada,
 *   la salida coincide.
 */

/* Arbol binario de busqueda. Implementación iterativa */

#include <stdio.h>
#include <stdlib.h>
#define True 1
#define False 0

typedef struct Arbol
{
    int info;                  /* clave */
    struct Arbol *izq;         /* claves menores */
    struct Arbol *der;         /* claves mayores */
} arbol;

/* Estructura para las pilas auxiliares. Pilas de árboles. */

typedef struct Pilas
{
    arbol *info;               /* puntero a un nodo del árbol */
    struct Pilas *cimaant;     /* elemento de debajo */
} pilas;

/* Estructuras para las cola auxiliar. Cola de árboles. */

typedef struct Nodoc
{
    arbol *info;               /* puntero a un nodo del árbol */
    struct Nodoc *sig;
} nodoc;

typedef struct
{
    nodoc *prim;               /* primero y último de la cola */
    nodoc *ulti;
} colas;

/* Rutinas para manipular el árbol */
void inicializar(arbol **a);
int vacio(arbol *a);
void insertar(arbol **a, int e);
arbol *construir(arbol *a, int e, arbol *b);
void borrar(arbol **a, int c);
void menor(arbol *a, int *e);
void eliminar(arbol **a);
void buscar(arbol **a, int c, int *encontrado);
void recorreras(arbol *a);
void recorrerdes(arbol *a);
void recorrerniveles(arbol *a);
void preorden(arbol *a);
void postorden(arbol *a);

/* funciones para el manejo de las pilas auxiliares */

void inicializarpa(pilas **p);
int vaciapa(pilas *p);
void apilarpa(pilas **p, arbol *e);
void desapilarpa(pilas **p, arbol **e);

/* funciones para el manejo de la cola auxiliar */

void inicializarca(colas *c);
int vaciaca(colas c);
void ponerca(colas *c, arbol *e);
void quitarca(colas *c);
void primeroca(colas c, arbol **e);

/* Implementación de las funciones para manipular el árbol */

void inicializar(arbol **a)
{
    *a = NULL;
}

int vacio(arbol *a)
{
    return a == NULL;
}

void buscar(arbol **a, int c, int *encontrado)
{
    arbol *pactual;            /* nodo que se examina */
    pactual = *a;
    *encontrado = False;
    while ((pactual != NULL) && !*encontrado)   /* CORRECCIÓN: el libro pone ! encontrado */
        if (pactual->info == c)
        {
            *encontrado = True;
            printf(" %d ", pactual->info);
        }
        else if (pactual->info > c)
            pactual = pactual->izq;
        else
            pactual = pactual->der;
}

arbol *construir(arbol *a, int e, arbol *b)
{
    arbol *nuevo;
    nuevo = (arbol *)malloc(sizeof(arbol));   /* CORRECCIÓN: sizeof(arbol*) */
    nuevo->info = e;
    nuevo->izq = a;
    nuevo->der = b;
    return nuevo;
}

void insertar(arbol **a, int e)
{
    arbol *pactual;            /* nodo que se examina */
    int encontradositio;       /* 1 cuando ya se insertó (o ya estaba) */
    if (vacio(*a))
        *a = construir(NULL, e, NULL);
    else
    {
        pactual = *a;
        encontradositio = False;
        while (!encontradositio)
        {
            if (pactual->info == e)
                encontradositio = True;      /* ya está: no se repite */
            else if (pactual->info > e)
            {
                if (pactual->izq == NULL)
                {
                    pactual->izq = construir(NULL, e, NULL);
                    encontradositio = True;
                }
                else
                    pactual = pactual->izq;
            }
            else
            {
                if (pactual->der == NULL)
                {
                    pactual->der = construir(NULL, e, NULL);
                    encontradositio = True;
                }
                else
                    pactual = pactual->der;
            }
        }
    }
}

void menor(arbol *a, int *e)
{
    arbol *pactual;
    pactual = a;
    while (pactual->izq != NULL)   /* el menor es el de más a la izquierda */
        pactual = pactual->izq;
    *e = pactual->info;
}

void eliminar(arbol **a)
{
    arbol *auxi;               /* nodo que se libera */
    int e;                     /* menor clave del subárbol derecho */
    if ((*a)->izq == NULL)
    {
        auxi = *a;
        *a = (*a)->der;
        free(auxi);
    }
    else if ((*a)->der == NULL)
    {
        auxi = *a;
        *a = (*a)->izq;
        free(auxi);            /* CORRECCIÓN: el libro pone free(a) */
    }
    else
    {
        menor((*a)->der, &e);
        (*a)->info = e;
        borrar(&(*a)->der, e);
    }
}

void borrar(arbol **a, int c)
{
    arbol *pactual;            /* padre del nodo que se examina */
    int buscando;
    if (*a != NULL)
    {
        if ((*a)->info == c)   /* es la raíz */
            eliminar(a);
        else
        {
            pactual = *a;
            buscando = True;
            while (buscando)
            {
                if (pactual->info > c)
                {
                    if (pactual->izq == NULL)
                        buscando = False;    /* no está */
                    else if (pactual->izq->info == c)
                    {
                        eliminar(&pactual->izq);
                        buscando = False;
                    }
                    else
                        pactual = pactual->izq;
                }
                else
                {
                    if (pactual->der == NULL)
                        buscando = False;
                    else if (pactual->der->info == c)
                    {
                        eliminar(&pactual->der);
                        buscando = False;
                    }
                    else
                        pactual = pactual->der;
                }
            }
        }
    }
}

/* Inorden iterativo (ascendente) con una pila */
void recorreras(arbol *a)
{
    arbol *pactual;
    pilas *pila;
    inicializarpa(&pila);
    pactual = a;
    while (!vacio(pactual) || !vaciapa(pila))
        if (pactual == NULL)
        {
            desapilarpa(&pila, &pactual);
            printf(" %d ", pactual->info);
            pactual = pactual->der;
        }
        else
        {
            apilarpa(&pila, pactual);
            pactual = pactual->izq;
        }
}

/* Inorden iterativo empezando por la derecha (descendente) */
void recorrerdes(arbol *a)
{
    arbol *pactual;
    pilas *pila;
    inicializarpa(&pila);
    pactual = a;
    while (!vacio(pactual) || !vaciapa(pila))
        if (pactual == NULL)
        {
            desapilarpa(&pila, &pactual);
            printf(" %d ", pactual->info);
            pactual = pactual->izq;
        }
        else
        {
            apilarpa(&pila, pactual);
            pactual = pactual->der;
        }
}

void recorrerniveles(arbol *a)
{
    arbol *pactual;
    colas cola;
    if (!vacio(a))
    {
        inicializarca(&cola);
        pactual = a;
        ponerca(&cola, a);
        while (!vaciaca(cola))
        {
            primeroca(cola, &pactual);
            quitarca(&cola);
            printf(" %d ", pactual->info);
            if (!vacio(pactual->izq))
                ponerca(&cola, pactual->izq);
            if (!vacio(pactual->der))
                ponerca(&cola, pactual->der);
        }
    }
}

void preorden(arbol *a)
{
    pilas *pila;               /* hijos derechos pendientes */
    arbol *pactual;
    inicializarpa(&pila);
    pactual = a;
    while (!vaciapa(pila) || !vacio(pactual))
        if (vacio(pactual))
            desapilarpa(&pila, &pactual);
        else
        {
            printf(" %d ", pactual->info);
            apilarpa(&pila, pactual->der);
            pactual = pactual->izq;
        }
}

void postorden(arbol *a)
{
    pilas *pila;               /* hijos izquierdos pendientes */
    pilas *vuelta;             /* nodos visitados (salen en postorden) */
    arbol *pactual;
    inicializarpa(&pila);
    inicializarpa(&vuelta);
    pactual = a;
    while (!vaciapa(pila) || !vacio(pactual))
        if (vacio(pactual))
            desapilarpa(&pila, &pactual);
        else
        {
            apilarpa(&vuelta, pactual);
            apilarpa(&pila, pactual->izq);
            pactual = pactual->der;
        };
    while (!vaciapa(vuelta))
    {
        desapilarpa(&vuelta, &pactual);
        printf(" %d ", pactual->info);
    }
}

/* Programa principal para probar el buen funcionamiento */

int main(void)   /* CAMBIO: int main() */
{
    int nm;                    /* número leído; 0 termina */
    arbol *a;
    char pausa;
    inicializar(&a);
    printf("Deme numero (0 -> Fin): ");
    if (scanf("%d", &nm) != 1)   /* CAMBIO: comprobar la lectura */
        nm = 0;
    while (nm != 0)
    {
        insertar(&a, nm);
        printf("Deme numero (0 -> Fin): ");
        if (scanf("%d", &nm) != 1)
            nm = 0;
    }
    printf("Preorden: \n");
    preorden(a);
    puts("");
    printf("Postorden: \n");
    postorden(a);
    puts("");
    printf("Niveles: \n");
    recorrerniveles(a);
    puts("");
    pausa = getchar();         /* CAMBIO: getch() */
    (void)pausa;
    return 0;
}

/* Pila de árboles. Implementación */

void inicializarpa(pilas **p)
{
    *p = NULL;
}

void desapilarpa(pilas **p, arbol **a)
{
    pilas *nn;
    if (vaciapa(*p))
        exit(1);
    *a = (*p)->info;
    nn = *p;
    *p = nn->cimaant;
    free(nn);
}

int vaciapa(pilas *p)
{
    return p == NULL;
}

void apilarpa(pilas **p, arbol *elemento)
{
    pilas *nn;
    nn = (pilas *)malloc(sizeof(pilas));   /* CORRECCIÓN: sizeof(pilas*) */
    nn->info = elemento;
    nn->cimaant = *p;
    *p = nn;
}

void inicializarca(colas *c)
{
    (*c).prim = NULL;
    (*c).ulti = NULL;
}

/* Cola de arboles. Implementación */

void ponerca(colas *c, arbol *e)
{
    nodoc *nn;
    nn = (nodoc *)malloc(sizeof(nodoc));   /* CORRECCIÓN: sizeof(nodoc*) */
    nn->info = e;
    nn->sig = NULL;
    if (vaciaca(*c))
        (*c).prim = nn;
    else
        (*c).ulti->sig = nn;
    (*c).ulti = nn;
}

void quitarca(colas *c)
{
    nodoc *nn;
    if (vaciaca(*c))
        exit(1);
    nn = (*c).prim;
    (*c).prim = (*c).prim->sig;
    if ((*c).prim == NULL)
        (*c).ulti = NULL;
    free(nn);
}

int vaciaca(colas c)
{
    return (c.prim == NULL) && (c.ulti == NULL);
}

void primeroca(colas c, arbol **e)
{
    *e = c.prim->info;
}
