/*
 * Problema 8.6 (resuelto) - Capítulo 8, "Problemas avanzados"
 * Páginas 183-186
 *
 * Enunciado:
 *   Escribir un programa que permita sumar, restar, y multiplicar
 *   polinomios con una única variable mediante listas enlazadas ordenadas
 *   decrecientemente.
 *
 * Análisis (libro): cada polinomio es una lista ordenada de mayor a menor
 * exponente; cada nodo guarda Exponente y Coeficiente (campo el).
 *   - AgregaTermino: añade el término al final (Primero/Ultimo).
 *   - SumaPolinomios: mezcla ordenada de p y q; si coinciden exponentes
 *     suma coeficientes y solo inserta si la suma no es cero.
 *   - CambiaDeSigno: cambia el signo de cada término de q.
 *   - RestaPolinomios: cambia el signo de q, suma, y vuelve a cambiarlo.
 *   - MultiplicaPorMonomio: multiplica coeficientes y suma exponentes.
 *   - MultiplicaPolinomios: suma p * (cada monomio de q).
 *   - NuevoNodo: crea un nodo para un término.
 *
 * Correcciones:
 *   - CambiaDeSigno termina con "*q = Aux;" y Aux vale NULL al salir del
 *     bucle: el polinomio q queda vacío, RestaPolinomios devuelve p sin
 *     restar nada y deja q con el signo cambiado (y la división del 8.7 no
 *     termina). Se quita esa línea.
 *   - Se quitan los ';' sobrantes tras el while y tras la llave final de
 *     CambiaDeSigno (-pedantic).
 * AÑADIDO: el libro no da main; se añade uno de prueba y una función para
 *   escribir polinomios. Compilar con -lm (usa fabs).
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct
{
    int Exponente;        /* grado del término */
    float Coeficiente;    /* coeficiente del término */
} Telemento;
struct polinomio
{
    Telemento el;                 /* término */
    struct polinomio *Sig;        /* siguiente término (de menor grado) */
};
typedef struct polinomio Polinomio;

Polinomio *NuevoNodo(Telemento el)
{
    Polinomio *NodoNuevo;
    NodoNuevo = (Polinomio *)malloc(sizeof(Polinomio));
    NodoNuevo->el = el;
    NodoNuevo->Sig = NULL;
    return NodoNuevo;
}

/* Agrega al polinomio con primer nodo Primero con último Ultimo el térmimo el */
void AgregaTermino(Telemento el, Polinomio **Primero, Polinomio **Ultimo)
{
    Polinomio *Aux;   /* nodo del nuevo término */
    Aux = NuevoNodo(el);
    if (*Ultimo == NULL)
        *Primero = Aux;          /* no hay elementos en la lista */
    else
        (*Ultimo)->Sig = Aux;
    *Ultimo = Aux;
}

void SumaPolinomios(Polinomio *p, Polinomio *q, Polinomio **Suma)
{   /* Efecto: suma los polinomios p y q y lo deja en Suma. Modifica Suma */
    float c;                      /* suma de coeficientes de igual exponente */
    Telemento e;                  /* término que se añade */
    Polinomio *Primero, *Ultimo;  /* primer y último nodo de la suma */
    Primero = NULL;
    Ultimo = NULL;                /* se crea la lista vacia de elementos */
    while ((p != NULL) && (q != NULL))
        if (p->el.Exponente == q->el.Exponente)
        {
            c = p->el.Coeficiente + q->el.Coeficiente;
            if (fabs(c) > 0.00001)
            {   /* c<>0 hay que añadir un nuevo elemento a la suma de polinomios */
                e.Coeficiente = c;
                e.Exponente = p->el.Exponente;
                AgregaTermino(e, &Primero, &Ultimo);
            }
            /* no necesita else: el coeficiente es cero y no se añade a la suma */
            p = p->Sig;
            q = q->Sig;           /* se avanza en los dos polinomios */
        }
        else if (p->el.Exponente > q->el.Exponente)
        {
            AgregaTermino(p->el, &Primero, &Ultimo);
            p = p->Sig;           /* se avanza solo en el polinomio p */
        }
        else
        {   /* q->el.Exponente > p->el.Exponente */
            AgregaTermino(q->el, &Primero, &Ultimo);
            q = q->Sig;           /* se avanza solo en el polinomio q */
        }
    /* O bien el polinomio p o bien el polinomio q se han terminado */
    while (p != NULL)
    {
        AgregaTermino(p->el, &Primero, &Ultimo);
        p = p->Sig;
    }
    while (q != NULL)
    {
        AgregaTermino(q->el, &Primero, &Ultimo);
        q = q->Sig;
    }
    *Suma = Primero;   /* Se toma el primer elemento de la lista como el polinomio suma */
}

void CambiaDeSigno(Polinomio **q)
{
    Polinomio *Aux;   /* recorre el polinomio q */
    Aux = *q;
    while (Aux != NULL)
    {
        Aux->el.Coeficiente = -Aux->el.Coeficiente;
        Aux = Aux->Sig;
    }
    /* CORRECCIÓN: el libro termina con "*q = Aux;" (Aux vale NULL) */
}

void RestaPolinomios(Polinomio *p, Polinomio *q, Polinomio **Suma)
{   /* al polinomio p le resta el polinomio q y lo deja en resta */
    CambiaDeSigno(&q);
    SumaPolinomios(p, q, Suma);
    CambiaDeSigno(&q);   /* para no modificar el polinomio q */
}

void MultiplicaPorMonomio(Polinomio *p, Polinomio *Monomio, Polinomio **Pro)
{   /* multiplica el polinomio p por el monomio y deja el resultado en Pro */
    Telemento x, y, z;            /* término de p, monomio y producto */
    Polinomio *Aux, *Primero, *Ultimo;
    Primero = NULL;
    Ultimo = NULL;
    Aux = p;
    y = Monomio->el;
    while (Aux != NULL)
    {
        x = Aux->el;
        z.Exponente = x.Exponente + y.Exponente;
        z.Coeficiente = x.Coeficiente * y.Coeficiente;
        AgregaTermino(z, &Primero, &Ultimo);
        Aux = Aux->Sig;
    }
    *Pro = Primero;
}

void MultiplicaPolinomios(Polinomio *p, Polinomio *q, Polinomio **Producto)
{   /* Efecto: multiplica p por q y lo deja en Producto. Modifica Producto */
    Polinomio *Aux, *Aux1, *ProductoAuxiliar;   /* p, recorrido de q y p * monomio */
    *Producto = NULL;
    Aux = p;
    Aux1 = q;
    while (Aux1 != NULL)          /* suma p * (cada monomio de q) */
    {
        MultiplicaPorMonomio(Aux, Aux1, &ProductoAuxiliar);
        SumaPolinomios(*Producto, ProductoAuxiliar, Producto);
        Aux1 = Aux1->Sig;
    }
}

/* AÑADIDO: escribe el polinomio, p. ej. 3x^2 - 1x^1 + 5x^0 */
void Escribe(Polinomio *p)
{
    if (p == NULL)
        printf("0");
    for (; p != NULL; p = p->Sig)
        printf("%+gx^%d ", p->el.Coeficiente, p->el.Exponente);
    printf("\n");
}

/* AÑADIDO: crea un polinomio a partir de n pares (coeficiente, exponente)
   ya ordenados de mayor a menor exponente */
Polinomio *Crea(const float c[], const int e[], int n)
{
    Polinomio *Primero = NULL, *Ultimo = NULL;
    Telemento t;
    int i;
    for (i = 0; i < n; i++)
    {
        t.Coeficiente = c[i];
        t.Exponente = e[i];
        AgregaTermino(t, &Primero, &Ultimo);
    }
    return Primero;
}

/* AÑADIDO: main de prueba */
int main(void)
{
    float cp[] = {3, -2, 5}, cq[] = {1, 2, -1};   /* coeficientes */
    int ep[] = {2, 1, 0}, eq[] = {3, 1, 0};       /* exponentes */
    Polinomio *p = Crea(cp, ep, 3);   /* 3x^2 - 2x + 5 */
    Polinomio *q = Crea(cq, eq, 3);   /* x^3 + 2x - 1 */
    Polinomio *r;                     /* resultado */
    printf("p     = "); Escribe(p);
    printf("q     = "); Escribe(q);
    SumaPolinomios(p, q, &r);
    printf("p + q = "); Escribe(r);
    RestaPolinomios(p, q, &r);
    printf("p - q = "); Escribe(r);
    printf("q     = "); Escribe(q);   /* q no debe cambiar */
    MultiplicaPolinomios(p, q, &r);
    printf("p * q = "); Escribe(r);
    return 0;
}
