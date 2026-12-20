/*
 * Ejercicio de examen 1.5 (resuelto) - "Ejercicios de examen" (final del libro)
 * Páginas 436-440
 *
 * Enunciado:
 *   1.5. Crear un programa con las funciones necesarias para la creación e
 *   inserción de elementos en un nuevo tipo de árbol AVL2 (AVL con factor de
 *   equilibrio 2). En una árbol AVL con factor de equilibrio 2 la altura
 *   entre los subárboles izquierdo y derecho de cualquier nodo no podrá
 *   diferir en más de 2 unidades..
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 439),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: cada nodo guarda también su altura, para calcular Fe sin
 *   casos especiales. Con las claves 80 90 40 30 50 20 60 70 y
 *   80 90 40 30 50 20 45 42 el programa da los árboles del libro.
 *
 * OBSERVACIÓN: en el último árbol del libro el 80 aparece con Fe=-1, pero
 *   solo tiene hijo derecho (90), así que su Fe es 1 (el programa escribe 1).
 *
 * La figura de ejemplos de factores de equilibrio de la página 438 se
 *   transcribe como árboles en texto. Los árboles de ejemplo con "Deme numero (0 -> Fin)" sí se
 *   transcriben: son salidas del programa (cada nodo con su Fe, el subárbol
 *   derecho arriba).
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *    Análisis
 *
 *    La inserción de un elemento en el árbol AVL2 utilizará el algoritmo usual de inserción de un nuevo elemento en un árbol
 *    binario modificado con la finalidad de conseguir que en ningún momento la altura de los subárboles izquierdo y derecho de
 *    un nodo difiera en más de dos unidades. Para poder determinar ésto con facilidad cada uno de los nodos de un AVL tendrá
 *    un campo donde almacenar su factor de equilibrio. El factor de equilibrio de un nodo debe oscilar entre -2, , -1, 0, 1 y 2, y
 *    cualquier otro valor implicaría la reestructuración del árbol.
 *
 * El proceso de inserción consistirá en:
 * • Comparar el elemento a insertar con el nodo raíz; si es mayor avanzar hacia el subárbol derecho, si es menor hacia el
 *   izquierdo y repetir la operación de comparación hasta encontrar un elemento igual o llegar al final del subárbol donde
 *   debiera estar el nuevo elemento.
 * • Cuando se llega al final es porque no se ha encontrado, por lo que se crea un nuevo nodo donde se coloca el elemento y,
 *   tras asignarle un cero como factor de equilibrio, se añade como hijo izquierdo o derecho del nodo anterior según corres-
 *   ponda por la comparación de sus campos de clasificación. En este momento también se activará un interruptor sw para
 *   indicar que el subarbol ha crecido en altura.
 * • Regresar por el camino de búsqueda y si sw está activo calcular el nuevo factor de equilibrio del nodo que está siendo visi-
 *   tado.
 *
 * Los casos a considerar cuando se actualiza el factor de equilibrio (Fe) de un nodo al que se llega tras haber efectuado una
 * inserción en su rama izquierda son:
 *
 * • La rama derecha es más alta que la izquierda en una o dos unidades, por tanto un nuevo elemento en la rama izquierda no
 *   consigue que el subárbol crezca, la altura del subárbol sigue siendo la de su rama derecha que es la mayor y sw se desac-
 *   tiva.
 * • Las ramas izquierda y derecha del nodo considerado tenían anteriormente la misma altura, o bien la rama izquierda era
 *   más alta que la derecha en una unidad, en ambos casos la inserción de un nuevo elemento en la rama izquierda incremen-
 *   ta la altura del subárbol izquierdo.
 * • La rama izquierda era más alta que la derecha en dos unidades y un nuevo elemento en la rama izquierda rompe el equi-
 *   librio del árbol y hace que sea necesaria su reestructuración. El subárbol reestructurado no ha crecido y por tanto no puede
 *   modificar la diferencia de alturas entre las ramas derecha e izquierda de los nodos superiores, sw se desactiva.
 *
 * La actualización del factor de equilibrio de un nodo al que se llega tras haber efectuado una inserción en su rama derecha
 * son similares:
 *
 * • La rama izquierda era más alta que la derecha, así que un nuevo elemento en la rama derecha no consigue que el subárbol
 *   crezca y sw se desactiva.
 * • Las ramas izquierda y derecha del nodo considerado tenían anteriormente la misma altura o bien la rama derecha era más
 *   alta que la izquierda en una unidad, por lo que, al insertar un elemento en la rama derecha, la altura del subárbol se incre-
 *   menta.
 * • La rama derecha era más alta que la izquierda en dos unidades y un nuevo elemento en la rama derecha rompe el equili-
 *   brio del árbol y hace que sea necesaria su reestructuración. La reestructuración consigue que la rama donde se ha inserta-
 *   do el elemento no crezca, entonces sw se desactiva.
 * • Durante el proceso de inserción, al actualizar los factores de equilibrio, si un nodo deja de cumpir el criterio de equilibrio
 *   (factor de equilibrio entre -2 y 2) el árbol deberá ser reestructurado. Reestructurar un árbol significa rotar los nodos del
 *   mismo.
 * • Cuando la inserción se ha efectuado en la rama derecha las distintas situaciones que pueden presentarse para el nodo des-
 *   equilibrado son:
 *
 *   Fe del nodo que requiere reestructuración (valor no permitido)                                         3     3      3      3
 *
 *   Fe del nodo anterior                                                                                   2     1    -1     -2
 *
 *   [Figura (página 438) transcrita a texto. "Por ejemplo:" siete árboles;
 *    o = nodo (el libro no da claves), I/D = hijo izquierdo/derecho, Fe =
 *    factor de equilibrio que muestra el libro:]
 *    Árbol 1:
 *      o (Fe 3)
 *      └─D o (Fe 2)
 *         └─D o
 *            └─D o
 *    Árbol 2:
 *      o (Fe 3)
 *      └─D o (Fe 1)
 *         ├─I o
 *         └─D o
 *            └─I o
 *    Árbol 3:
 *      o (Fe 3)
 *      └─D o (Fe -1)
 *         ├─I o
 *         │  └─I o
 *         └─D o
 *    Árbol 4:
 *      o (Fe 3)
 *      └─D o (Fe -2)
 *         └─I o
 *            └─D o
 *    Árbol 5:
 *      o (Fe 3)
 *      ├─I o
 *      └─D o (Fe -2)
 *         ├─I o (Fe -2)
 *         │  └─I o
 *         │     └─D o
 *         └─D o
 *    Árbol 6:
 *      o (Fe 3)
 *      ├─I o
 *      └─D o (Fe -2)
 *         ├─I o (Fe 2)
 *         │  └─I o
 *         │     └─D o
 *         └─D o
 *    Árbol 7:
 *      o (Fe -3)
 *      └─D o (Fe -2)
 *         └─I o (Fe -1)
 *            └─I o
 *
 *   Se originarán pues rotaciones derecha-derecha y derecha izquierda. En las rotaciones derecha izquierda para el cálculo del
 *   factor de equilibrio es necesario tener en cuenta también la situación del antepenúltimo nodo visitado.
 *
 *    Fe del nodo que requiere reestructuración                               3        3    3        3       3       3       3   3
 *
 *    Fe del nodo anterior                                                    -1      -1   -1       -1      -2      -2   -2      -2
 *
 *    Fe del nodo anterior al anterior                                        1        2   -1       -2       1       2   -1      -2
 *
 *   Las inserciones en la rama izquierda del nodo que se está considerando plantean situaciones simétricas.
 *
 *    Fe del nodo que requiere reestructuración (valor no permitido)                                        -3      -3   -3      -3
 *
 *    Fe del nodo anterior                                                                                  2        1   -1      -2
 *
 *   Por ejemplo, dado el siguiente árbol.
 *
 *       90 (Fe=0)
 *    80 (Fe=-2)
 *                 60 (Fe=0)
 *            50 (Fe=1)
 *        40 (Fe=0)
 *            30 (FE=-1)
 *                 20 (Fe=0)
 *
 *    Deme numero (0 -> Fin): 70
 *
 * al insertar el 70 se requiere una rotación izquierda-derecha,
 *
 *  Fe del nodo que requiere reestructuración                      -3
 *
 *  Fe del nodo anterior                                            1
 *
 *  Fe del nodo anterior al anterior                                2
 *
 * y el resultado que se obtiene es:
 *
 *          90 (Fe=0)
 *      80 (Fe=-1)
 *               70 (Fe=0)
 *          60 (Fe=1)
 *  50 (Fe=0)
 *      40 (FE=-2)
 *           30 (Fe=-1)
 *                20 (Fe=0)
 *
 * Si el árbol hubiera sido este otro
 *
 *          90 (Fe=0)
 *  80 (Fe=-2)
 *              50 (Fe=-1)
 *                    45 (Fe=0)
 *          40 (Fe=0)
 *              30 (Fe=-1)
 *                    20 (Fe=0)
 *
 *  Deme numero (0 -> Fin): 42
 *
 * y se inserta el 42 la situación que se produce es:
 *
 *  Fe del nodo que requiere reestructuración                      -3
 *
 *  Fe del nodo anterior                                            1
 *
 *  Fe del nodo anterior al anterior                               -2
 *
 * lo que también se arregla con rotación izquierda-derecha.
 *
 *          90 (Fe=0)
 *      80 (Fe=-1)
 *  50 (Fe=-1)
 *          45 (Fe=-1)
 *                42 (Fe=0)
 *      40 (FE=0)
 *           30 (Fe=-1)
 *               20 (Fe=0)
 *
 * Codificación (Se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

/* Árbol AVL2: en cada nodo las alturas de los subárboles pueden diferir
   hasta en 2. Fe = altura(der) - altura(izq) debe estar entre -2 y 2. */
typedef struct Nodo
{
    int clave;
    int Fe;                    /* factor de equilibrio */
    int altura;                /* para calcular Fe sin errores */
    struct Nodo *izq, *der;
} Nodo;

int altura(Nodo *a) { return a == NULL ? 0 : a->altura; }

void actualiza(Nodo *a)        /* recalcula altura y Fe de a */
{
    int hi = altura(a->izq), hd = altura(a->der);
    a->altura = 1 + (hi > hd ? hi : hd);
    a->Fe = hd - hi;
}

Nodo *rotacionDerecha(Nodo *a) /* sube el hijo izquierdo */
{
    Nodo *b = a->izq;
    a->izq = b->der;
    b->der = a;
    actualiza(a);
    actualiza(b);
    return b;
}

Nodo *rotacionIzquierda(Nodo *a)   /* sube el hijo derecho */
{
    Nodo *b = a->der;
    a->der = b->izq;
    b->izq = a;
    actualiza(a);
    actualiza(b);
    return b;
}

/* Reestructura un nodo con Fe 3 o -3. Como en las tablas del libro, la
   rotación la decide el Fe del nodo anterior (el hijo por el que se
   insertó): con el mismo signo es simple (derecha-derecha o
   izquierda-izquierda); con signo contrario, doble (derecha-izquierda o
   izquierda-derecha). */
Nodo *reestructurar(Nodo *a)
{
    if (a->Fe == 3)
    {
        if (a->der->Fe < 0)
            a->der = rotacionDerecha(a->der);
        return rotacionIzquierda(a);
    }
    if (a->izq->Fe > 0)
        a->izq = rotacionIzquierda(a->izq);
    return rotacionDerecha(a);
}

/* Inserción recursiva: baja por el camino de búsqueda y, al volver,
   actualiza los Fe (el papel del interruptor sw lo hace la altura: si no
   cambia, los Fe de arriba tampoco). */
Nodo *insertar(Nodo *a, int c)
{
    if (a == NULL)
    {
        a = malloc(sizeof(Nodo));
        if (a == NULL)
            exit(1);
        a->clave = c;
        a->Fe = 0;
        a->altura = 1;
        a->izq = a->der = NULL;
        return a;
    }
    if (c < a->clave)
        a->izq = insertar(a->izq, c);
    else if (c > a->clave)
        a->der = insertar(a->der, c);
    else
        return a;              /* ya existe: no se inserta */
    actualiza(a);
    if (a->Fe > 2 || a->Fe < -2)
        a = reestructurar(a);
    return a;
}

/* Escribe el árbol girado: el subárbol derecho arriba, como en el libro */
void dibujar(Nodo *a, int nivel)
{
    if (a != NULL)
    {
        dibujar(a->der, nivel + 1);
        printf("%*s%d (Fe=%d)\n", 4 * nivel, "", a->clave, a->Fe);
        dibujar(a->izq, nivel + 1);
    }
}

void liberar(Nodo *a)
{
    if (a != NULL)
    {
        liberar(a->izq);
        liberar(a->der);
        free(a);
    }
}

int main(void)
{
    Nodo *raiz = NULL;
    int x;
    for (;;)
    {
        printf("Deme numero (0 -> Fin): ");
        if (scanf("%d", &x) != 1 || x == 0)
            break;
        raiz = insertar(raiz, x);
        printf("\n");
        dibujar(raiz, 0);
    }
    liberar(raiz);
    return 0;
}
