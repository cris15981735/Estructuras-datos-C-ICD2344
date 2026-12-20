/*
 * Problema 13.12 (resuelto) - Capítulo 13, "Problemas avanzados"
 * Páginas 302-303
 *
 * Enunciado:
 *   Elaborar un programa que lea desde teclado una expresión en notación
 *   infija y únicamente con los paréntesis mínimos necesarios para su
 *   correcta interpretación y genere el árbol de expresión correspondiente.
 *   El programa debe además recorrer el árbol y, como resultado de dicho
 *   recorrido, presentar por pantalla la expresión, en cualquier tipo de
 *   notación (infija, prefija o postfija). Por último debe efectuar su
 *   evaluación. Los posibles operadores son: +,-,*,/,^.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 303),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 *  Análisis
 *
 *  Las estructuras de datos auxiliares necesarias para resolver el problema serán una pila de caracteres donde almacenar los
 *  operadores y una pila para almacenar punteros a los nodos del árbol.
 *
 *     La expresión será leída de teclado mediante una variable de tipo cadena que almacenará caracteres alfanuméricos. Dichos
 * caracteres se irán analizando uno por uno y, según su valor, se les considerará operadores u operandos. Se supone que los ope-
 * randos se encuentran representados mediante letras mayúsculas, los operadores pueden ser +, -, *, / , potenciación ^ y que,
 * dado que la expresión se proporciona en notación infija, podrán aparecer en ella paréntesis de apertura y cierre. Para que se
 * pueda evaluar la expresión es necesario disponer de los valores numéricos de los operandos. El valor numérico de un ope-
 * rando se encuentra en la correspondiente posición del vector double operandos[26], de tal forma que si los operandos
 * son A, D, G, los valores se guardan en las posiciones: operandos[0], operandos[3], operandos[6] respectivamente.
 *     Los pasos para construir el árbol de expresiones fueron comentados en la pregunta teórica correspondiente. Allí se veía
 * que, para su construcción, era preciso comparar la prioridad de los operadores y considerar que un operador extrae de la pila
 * de operadores todos aquellos que encuentra con mayor o igual prioridad que él. También se comentó que el parénteis es un
 * caso especial, pues aunque tiene la mayor prioridad sólo se saca cuando aparece un paréntesis derecho. Esto se puede solu-
 * cionar considerando prioridades distintas para este operador segun esté dentro o fuera de la pila, así dentro de la pila se le
 * asigna el valor más bajo para que ningún otro operador lo pueda extraer y fuera de la pila el valor más alto para que tam-
 * poco él pueda extraer a ningún otro. Las prioridades para que todo esto se efectúe del modo adecuado se otorgan en las fun-
 *                                                                  ciones prioridadd y prioridadf que gestionan
 *      Operador             Prioridad             Prioridad        respectivamente la prioridad de los operadores dentro y fuera
 *                            dentro                 fuera          de la pila, es decir cuando se toma el operador de la expresión.
 *                                                                  Aunque el enunciado del problema sólo pide una de ellas, el
 *          '('                  -1                    5            programa recorrerá el árbol para presentar la expresión alma-
 *          '^'                   3                    4            cenada en los tres tipos de notaciones infija, prefija y postfija.
 *        '/','*'                 2                    2            La forma habitual de escribir operaciones aritméticas es
 *        '+','-'                1                     1            situando el operador entre sus dos operandos, la llamada nota-
 *                                                                  ción infija. Esta forma de notación obliga en muchas ocasio-
 *                                                                  nes a utilizar paréntesis para indicar el orden de evaluación.
 *                                                                  Estos paréntesis obligados son los únicos que proporcionará el
 * usuario cuando teclee la expresión. Para mostrar la expresión almacenada en el árbol en notación infija se necesitará efec-
 * tuar un recorrido en inorden y mandar escribir directamente los paréntesis en el lugar adecuado, si las prioridades que indi-
 * ca dicho recorrido difieren de las generales adoptadas por omisión.
 *    La notación en la que el operador se coloca delante de los dos operandos se denomina prefija o polaca (en honor del mate-
 * mático polaco que la estudió) y, en ella, no es necesario el uso de paréntesis al escribir la expresión, pues el orden en que se
 * van a realizar las operaciones está determinado por la posición de los operadores y operandos en la expresión. Coincide con
 * el recorrido del árbol en preorden.
 *     La notación postfija o polaca inversa coloca el operador a continuación de sus dos operandos. Efectuando un reco-
 * rrido postorden del árbol se obtiene la expresión en esta notación.
 *     La función evaluar, recursiva, opera el resultado de evaluar dos subexpresiones según las reglas establecidas en ope-
 * rar. El algoritmo de evaluación es aplicable para los operadores algebraicos binarios: +, -, *, / y potenciación (^).
 *
 * Codificación (En página Web del libro)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAXEXP 80              /* longitud máxima de la expresión */

typedef struct Nodo
{
    char c;                    /* operador u operando (letra mayúscula) */
    struct Nodo *izq, *der;
} Nodo;

double operandos[26];          /* valor de A en [0], de B en [1], ... */

/* Prioridad dentro de la pila: '(' la más baja para que nadie la saque */
int prioridadd(char op)
{
    switch (op)
    {
    case '(': return -1;
    case '^': return 3;
    case '*': case '/': return 2;
    default: return 1;         /* '+', '-' */
    }
}

/* Prioridad fuera de la pila: '(' la más alta para que no saque a nadie.
   '^' fuera (4) es mayor que dentro (3): así a^b^c se agrupa a^(b^c). */
int prioridadf(char op)
{
    switch (op)
    {
    case '(': return 5;
    case '^': return 4;
    case '*': case '/': return 2;
    default: return 1;
    }
}

Nodo *crear(char c, Nodo *izq, Nodo *der)
{
    Nodo *n = malloc(sizeof(Nodo));
    if (n == NULL)
        exit(1);
    n->c = c;
    n->izq = izq;
    n->der = der;
    return n;
}

/* Saca un operador de su pila y lo une, en un nodo nuevo, con los dos
   últimos subárboles de la pila de punteros (el de arriba es el derecho). */
int reducir(char ops[], int *nops, Nodo *arb[], int *narb)
{
    Nodo *der, *izq;
    if (*narb < 2)
        return 0;              /* faltan operandos */
    der = arb[--*narb];
    izq = arb[--*narb];
    arb[(*narb)++] = crear(ops[--*nops], izq, der);
    return 1;
}

/* Construye el árbol de la expresión infija. Devuelve NULL si es errónea.
   La pila ops guarda operadores; la pila arb, punteros a subárboles. */
Nodo *construir(const char *e)
{
    char ops[MAXEXP];
    Nodo *arb[MAXEXP];
    int nops = 0, narb = 0, i;
    char c;
    for (i = 0; e[i] != '\0'; i++)
    {
        c = e[i];
        if (c == ' ')
            continue;
        if (isupper((unsigned char)c))
            arb[narb++] = crear(c, NULL, NULL);
        else if (c == ')')
        {                      /* se saca hasta el '(' correspondiente */
            while (nops > 0 && ops[nops - 1] != '(')
                if (!reducir(ops, &nops, arb, &narb))
                    return NULL;
            if (nops == 0)
                return NULL;   /* falta '(' */
            nops--;            /* se descarta el '(' */
        }
        else if (strchr("+-*/^(", c) != NULL)
        {   /* saca los de prioridad mayor o igual que la suya */
            while (nops > 0 && prioridadd(ops[nops - 1]) >= prioridadf(c))
                if (!reducir(ops, &nops, arb, &narb))
                    return NULL;
            ops[nops++] = c;
        }
        else
            return NULL;       /* carácter no válido */
    }
    while (nops > 0)
        if (ops[nops - 1] == '(' || !reducir(ops, &nops, arb, &narb))
            return NULL;
    return narb == 1 ? arb[0] : NULL;
}

void prefija(Nodo *a)          /* preorden */
{
    if (a != NULL)
    {
        printf("%c", a->c);
        prefija(a->izq);
        prefija(a->der);
    }
}

void postfija(Nodo *a)         /* postorden */
{
    if (a != NULL)
    {
        postfija(a->izq);
        postfija(a->der);
        printf("%c", a->c);
    }
}

/* Infija (inorden) con los paréntesis mínimos: un hijo operador va entre
   paréntesis si su prioridad es menor que la del padre, o igual y está en
   el lado que cambiaría el orden de evaluación (a la derecha para + - * /,
   a la izquierda para ^). */
void infija(Nodo *a)
{
    int pa, pi, pd, parI, parD;
    if (a == NULL)
        return;
    if (a->izq == NULL)        /* operando */
    {
        printf("%c", a->c);
        return;
    }
    pa = prioridadd(a->c);
    pi = a->izq->izq ? prioridadd(a->izq->c) : 9;   /* 9: operando */
    pd = a->der->izq ? prioridadd(a->der->c) : 9;
    parI = pi < pa || (pi == pa && a->c == '^');
    parD = pd < pa || (pd == pa && a->c != '^');
    if (parI) printf("(");
    infija(a->izq);
    if (parI) printf(")");
    printf("%c", a->c);
    if (parD) printf("(");
    infija(a->der);
    if (parD) printf(")");
}

double operar(char op, double x, double y)
{
    switch (op)
    {
    case '+': return x + y;
    case '-': return x - y;
    case '*': return x * y;
    case '/': return x / y;
    default: return pow(x, y); /* '^' */
    }
}

double evaluar(Nodo *a)        /* recursiva: evalúa las dos subexpresiones */
{
    if (a->izq == NULL)
        return operandos[a->c - 'A'];
    return operar(a->c, evaluar(a->izq), evaluar(a->der));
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
    char e[MAXEXP + 2];        /* expresión leída */
    int usado[26] = {0};       /* qué letras aparecen */
    int i;
    Nodo *a;
    printf("Expresión infija (operandos A-Z): ");
    if (fgets(e, sizeof e, stdin) == NULL)
        return 1;
    e[strcspn(e, "\n")] = '\0';
    if ((a = construir(e)) == NULL)
    {
        puts("Expresión no válida");
        return 1;
    }
    printf("Infija:   "); infija(a);   printf("\n");
    printf("Prefija:  "); prefija(a);  printf("\n");
    printf("Postfija: "); postfija(a); printf("\n");
    for (i = 0; e[i] != '\0'; i++)
        if (isupper((unsigned char)e[i]) && !usado[e[i] - 'A'])
        {
            usado[e[i] - 'A'] = 1;
            printf("Valor de %c: ", e[i]);
            if (scanf("%lf", &operandos[e[i] - 'A']) != 1)
                return 1;
        }
    printf("Resultado: %g\n", evaluar(a));
    liberar(a);
    return 0;
}
