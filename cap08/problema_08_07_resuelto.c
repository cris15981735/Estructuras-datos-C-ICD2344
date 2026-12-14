/*
 * Problema 8.7 (resuelto) - Capítulo 8, "Problemas avanzados"
 * Páginas 186-189
 *
 * Enunciado:
 *   Añadir al ejercicio 8.6 funciones para dividir dos polinomios, calcular
 *   el valor de un polinomio en un punto, leer un polinomio, y calcular el
 *   polinomio derivada.
 *
 * Análisis (libro):
 *   - DividePolinomios: divide p por q con el algoritmo clásico y deja
 *     Cociente y Resto.
 *   - Valor: evalúa p en el punto x.
 *   - Deriva: deriva p y deja el resultado en el propio p.
 *   - InsertarOrden: inserta un término manteniendo el orden descendente
 *     (supone que no hay exponentes repetidos).
 *   - LeePolinomio: lee pares "coeficiente exponente" no necesariamente
 *     ordenados; termina con un exponente negativo.
 *
 * OBSERVACIÓN: si el divisor es una constante (exponente 0), cuando el
 *   dividendo queda en NULL se pone expdeDividendo = 0 >= 0 y el bucle no
 *   termina. Se conserva; el main divide por un polinomio de grado >= 1.
 * Correcciones: ninguna en este código; las del 8.6 van en la dependencia.
 * CAMBIO: LeePolinomio comprueba lo que devuelve scanf; si la entrada se
 *   acaba o no es un número, termina el polinomio (el libro quedaría en un
 *   bucle infinito).
 * AÑADIDO: en InsertarOrden se inicializa Anterior = NULL (con -O2 gcc
 *   avisa de que podría usarse sin valor; no cambia la lógica).
 * AÑADIDO: main de prueba que lee dos polinomios de la entrada.
 *   Ejemplo de entrada (p = x^3 - 2x^2 - 4, q = x - 3):
 *     1 3  -2 2  -4 0  0 -1
 *     1 1  -3 0  0 -1
 *   Compilar con -lm (usa pow y fabs).
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* DEPENDENCIA: tipos y funciones del problema 8.6 (con su corrección en
   CambiaDeSigno) */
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
/* FIN DEPENDENCIA */

/* divide el polinomio p por el polinomio q y obtiene el Cociente y el Resto */
void DividePolinomios(Polinomio *p, Polinomio *q, Polinomio **Cociente,
                      Polinomio **Resto)
{
    Polinomio *Dividendo, *Divisor;      /* lo que queda por dividir y q */
    Polinomio *Multiplicando, *Suma;     /* término del cociente y divisor * término */
    Polinomio *Primero, *Ultimo;         /* lista del cociente */
    Telemento x, y, z;                   /* 1.er término del dividendo, del divisor y cociente */
    int expdeDividendo, expdeDivisor;    /* grados actuales */
    Dividendo = p;
    Divisor = q;
    Primero = NULL;
    Ultimo = NULL;
    if (Divisor == NULL)
        expdeDivisor = 32767;            /* divisor nulo: no se entra al bucle */
    else
    {
        expdeDivisor = Divisor->el.Exponente;
        y = Divisor->el;
    }
    if (Dividendo == NULL)
        expdeDividendo = 0;
    else
    {
        expdeDividendo = Dividendo->el.Exponente;
        x = Dividendo->el;
    }
    while (expdeDividendo >= expdeDivisor)
    {
        z.Exponente = x.Exponente - y.Exponente;      /* siguiente término del cociente */
        z.Coeficiente = x.Coeficiente / y.Coeficiente;
        Multiplicando = NuevoNodo(z);
        MultiplicaPolinomios(Divisor, Multiplicando, &Suma);
        AgregaTermino(z, &Primero, &Ultimo);
        RestaPolinomios(Dividendo, Suma, &Dividendo); /* dividendo - divisor * z */
        if (Dividendo == NULL)
            expdeDividendo = 0;
        else
        {
            expdeDividendo = Dividendo->el.Exponente;
            x = Dividendo->el;
        }
    }
    *Cociente = Primero;
    *Resto = Dividendo;
}

/* Evalúa el polinomio p en el punto x */
float Valor(Polinomio *p, float x)
{
    Polinomio *Aux;   /* recorre p */
    float Suma;       /* valor acumulado */
    Telemento z;
    Suma = 0;
    Aux = p;
    while (Aux != NULL)
    {
        z = Aux->el;
        Suma = Suma + z.Coeficiente * pow(x, z.Exponente);
        Aux = Aux->Sig;
    }
    return (Suma);
}

/* Deriva el polinomio p simbólicamente y deja el resultado en el propio p */
void Deriva(Polinomio **p)
{
    Polinomio *Aux, *Anterior;   /* nodo actual y anterior */
    Telemento y;                 /* término que se deriva */
    int sw;                      /* 1 si hay que liberar el término constante */
    Aux = *p;
    Anterior = NULL;
    sw = 0;
    while (Aux != NULL)
    {
        y = Aux->el;
        if (y.Exponente == 0)
        {   /* Como el polinomio está ordenado descendentemente hay que borrar el
               ultimo elemento de p ya que la derivada de una constante es cero */
            if (Anterior == NULL)
                *p = NULL;
            else
                Anterior->Sig = NULL;
            Anterior = Aux;
            Aux = NULL;
            sw = 1;
        }
        else
        {
            y.Coeficiente = y.Coeficiente * y.Exponente;
            y.Exponente--;
            Aux->el = y;
            Anterior = Aux;
            Aux = Aux->Sig;
        }
        if (sw)
            free(Anterior);
    }
}

/* Inserta e en la lista manteniéndola ordenada descendentemente */
void InsertarOrden(Polinomio **L, Telemento e)
{
    int Encontrado;                   /* 1 al llegar a un exponente <= el de e */
    Polinomio *Nuevo, *Aux, *Anterior;
    Nuevo = NuevoNodo(e);
    Aux = *L;
    Anterior = NULL;                  /* AÑADIDO: evita el aviso de variable sin valor */
    Encontrado = 0;
    while ((Aux != NULL) && (!Encontrado))
        if (Aux->el.Exponente > e.Exponente)
        {
            Anterior = Aux;
            Aux = Aux->Sig;
        }
        else
            Encontrado = 1;
    if (Aux == *L)                    /* va el primero */
    {
        Nuevo->Sig = *L;
        *L = Nuevo;
    }
    else
    {
        Nuevo->Sig = Aux;
        Anterior->Sig = Nuevo;
    }
}

/* Lee el polinomio p no necesariamente ordenado pero sin términos repetidos */
void LeePolinomio(Polinomio **p)
{
    Telemento x;   /* término leído */
    *p = NULL;
    do
    {
        if (scanf("%f %d", &x.Coeficiente, &x.Exponente) != 2)
            x.Exponente = -1;         /* CAMBIO: fin de la entrada = fin del polinomio */
        if (x.Exponente >= 0)
            InsertarOrden(p, x);
    } while (x.Exponente >= 0);
}

/* AÑADIDO: escribe el polinomio */
void Escribe(Polinomio *p)
{
    if (p == NULL)
        printf("0");
    for (; p != NULL; p = p->Sig)
        printf("%+gx^%d ", p->el.Coeficiente, p->el.Exponente);
    printf("\n");
}

/* AÑADIDO: main de prueba */
int main(void)
{
    Polinomio *p, *q, *c, *r;   /* dividendo, divisor, cociente y resto */
    printf("Polinomio p (pares coeficiente exponente, termina con exponente < 0):\n");
    LeePolinomio(&p);
    printf("Polinomio q:\n");
    LeePolinomio(&q);
    printf("p = "); Escribe(p);
    printf("q = "); Escribe(q);
    DividePolinomios(p, q, &c, &r);
    printf("cociente = "); Escribe(c);
    printf("resto    = "); Escribe(r);
    printf("p(2) = %g\n", Valor(p, 2));
    Deriva(&p);
    printf("p' = "); Escribe(p);
    return 0;
}
