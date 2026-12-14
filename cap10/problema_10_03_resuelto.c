/*
 * Problema 10.3 (resuelto) - Capítulo 10, "Problemas resueltos básicos"
 * Páginas 228-229
 *
 * Enunciado:
 *   Escribir una función que reciba una expresión en notación postfija y la
 *   evalúe.
 *
 * Análisis (libro): basta una pila de números reales y una función valor
 * que calcule el valor de los operandos: cada operando se apila; cada
 * operador saca dos valores, opera y apila el resultado. Al final la cima
 * es el resultado.
 *
 * Correcciones:
 *   - Llama a "operador", pero la función del 10.2 se llama "Operador" (C
 *     distingue mayúsculas): no compila. Se usa Operador.
 * OBSERVACIÓN: valor(c) devuelve (float)c, es decir, el código ASCII del
 *   carácter: "34+" da 51 + 52 = 103, no 7. Para operandos de un dígito
 *   sería c - '0'. Se conserva; el main muestra el efecto.
 * CAMBIO: en el for, strlen se convierte a int (aviso de signo).
 * AÑADIDO: includes (string.h, math.h) y main de prueba. Compilar con -lm.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* DEPENDENCIA: pila del problema 10.1 (elementos float) y Operador del 10.2 */
typedef float TipoElemento;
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

int Operador(char ch)
{
    return (ch == '(' || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^');
}
/* FIN DEPENDENCIA */

float valor(char c)
{
    return (float)c;           /* OBSERVACIÓN: código ASCII, no el dígito */
}

float evaluar(char post[80])
{
    float valor1, valor2, valor3;   /* operandos izquierdo y derecho, y resultado */
    int i;
    Pila *P;                   /* pila de valores */
    VaciaP(&P);
    for (i = 0; i < (int)strlen(post); i++)   /* CAMBIO: (int) evita aviso de signo */
        if (Operador(post[i]))  /* CORRECCIÓN: el libro pone operador */
        {
            valor2 = PrimeroP(P);   /* el de arriba es el operando derecho */
            BorrarP(&P);
            valor1 = PrimeroP(P);
            BorrarP(&P);
            switch (post[i])
            {
            case '^': valor3 = pow(valor1, valor2); break;
            case '/': valor3 = valor1 / valor2; break;
            case '*': valor3 = valor1 * valor2; break;
            case '+': valor3 = valor1 + valor2; break;
            case '-': valor3 = valor1 - valor2;
            }
            AnadeP(&P, valor3);
        }
        else
        {
            valor3 = valor(post[i]);
            AnadeP(&P, valor3);
        }
    valor1 = PrimeroP(P);
    BorrarP(&P);
    return valor1;
}

/* AÑADIDO: main de prueba */
int main(void)
{
    char e1[80] = "34+";       /* 51 + 52 con valor() del libro */
    char e2[80] = "AB*C-";     /* 65 * 66 - 67 */
    printf("%s = %g\n", e1, evaluar(e1));
    printf("%s = %g\n", e2, evaluar(e2));
    return 0;
}
