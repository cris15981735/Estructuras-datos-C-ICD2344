/*
 * Problema 10.2 (resuelto) - Capítulo 10, "Problemas resueltos básicos"
 * Páginas 226-228
 *
 * Enunciado:
 *   Escribir una programa que lea una expresión en notación infija y la
 *   pase a notación postfija.
 *
 * Análisis (libro): se usa una pila de caracteres. El paréntesis abierto
 * es un operador ficticio con prioridad muy alta fuera de la pila (5) y muy
 * baja dentro (0), para que todo operador entre en la pila si la cima es
 * "(". PrioridadDentro y PrioridadFuera dan la prioridad de cada operador
 * dentro y fuera de la pila; Operador decide si un carácter es operador;
 * Postfija hace la conversión.
 *
 * CAMBIO: "void main" pasa a "int main"; gets (eliminada del estándar C11)
 *   pasa a fgets mediante leeLinea; en el for, strlen se convierte a int
 *   para comparar con i sin aviso de signo.
 * Salida del libro (comprobada, igual):
 *   expresion a pasar a postfija
 *   a+b*(c-d)+e
 *   Postfija
 *   abcd-*+e+
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* DEPENDENCIA: pila del problema 10.1 con elementos char (así lo indica el
   libro al mostrar la salida) */
typedef char TipoElemento;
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

int PrioridadDentro(char opdor)
{
    switch (opdor)
    {
    case '(': return 0;
    case '^': return 3;
    case '/': return 2;
    case '*': return 2;
    case '+': return 1;
    case '-': return 1;
    }
    return 0;
}

int PrioridadFuera(char opdor)
{
    switch (opdor)
    {
    case '(': return 5;
    case '^': return 4;
    case '/': return 2;
    case '*': return 2;
    case '+': return 1;
    case '-': return 1;
    }
    return 0;
}

int Operador(char ch)
{
    return (ch == '(' || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
}

void Postfija(char Linea[80], char post[80])
{
    Pila *P;                   /* pila de operadores */
    char ch, aux[2];           /* cima de la pila; aux: carácter suelto como cadena */
    int i, Apilado;            /* posición en Linea; 1 cuando el operador ya entró */
    VaciaP(&P);
    aux[1] = '\0';
    post[0] = '\0';
    for (i = 0; i < (int)strlen(Linea); i++)   /* CAMBIO: (int) */
        if (Operador(Linea[i]))
        {   /* saca los de prioridad >= y luego apila el operador */
            Apilado = 0;
            while (!Apilado)
                if (EsVaciaP(P))
                {
                    AnadeP(&P, Linea[i]);
                    Apilado = 1;
                }
                else
                {
                    ch = PrimeroP(P);
                    if (PrioridadDentro(ch) >= PrioridadFuera(Linea[i]))
                    {
                        aux[0] = ch;
                        strcat(post, aux);
                        BorrarP(&P);
                    }
                    else
                    {
                        AnadeP(&P, Linea[i]);
                        Apilado = 1;
                    }
                }
        }
        else if (Linea[i] == ')')
        {   /* saca hasta el paréntesis abierto */
            ch = PrimeroP(P);
            BorrarP(&P);
            while (ch != '(')
            {
                aux[0] = ch;
                strcat(post, aux);
                ch = PrimeroP(P);
                BorrarP(&P);
            }
        }
        else   /* operando: pasa directamente a la salida */
        {
            aux[0] = Linea[i];
            strcat(post, aux);
        }
    while (!EsVaciaP(P))       /* vacía lo que quede en la pila */
    {
        ch = PrimeroP(P);
        BorrarP(&P);
        aux[0] = ch;
        strcat(post, aux);
    }
}

/* CAMBIO: lee una línea con fgets y quita el salto de línea (sustituye a gets) */
static void leeLinea(char *s, int tam)
{
    if (fgets(s, tam, stdin) != NULL)
        s[strcspn(s, "\n")] = '\0';
    else
        s[0] = '\0';
}

int main(void)   /* CAMBIO: el libro pone void main */
{
    char post[80], Linea[80];  /* expresión postfija e infija */
    puts(" expresion a pasar a Postfija\n");
    leeLinea(Linea, 80);       /* CAMBIO: gets(Linea) */
    Postfija(Linea, post);
    puts("\n Postfija\n");
    puts(post);
    return 0;
}
