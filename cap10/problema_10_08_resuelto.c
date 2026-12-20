/*
 * Problema 10.8 (resuelto) - Capítulo 10, "Problemas resueltos avanzados"
 * Página 241
 *
 * Enunciado:
 *   Dispone de una baraja española. Se trata de colocar las cuarenta cartas
 *   en sus correspondientes palos por orden creciente, partiendo
 *   inicialmente de las cartas previamente barajadas y disponiendo de un
 *   montón de descartes. Al comenzar el juego, los palos están vacíos, y
 *   sólo se puede colocar en cada uno (el as correspondiente). El juego
 *   funciona de la siguiente forma, se toman cartas de la baraja por parejas
 *   y se van colocando en el montón de descartes, de forma que la carta
 *   extraída en el primer lugar queda por debajo de la segunda en el montón
 *   de descartes. En la última extracción sólo se tomará una carta si en la
 *   baraja queda una. Tras haber puesto una pareja en el montón de
 *   descartes, se llevan todas las cartas que sean posibles a los palos,
 *   teniendo en cuenta que sólo es accesible en cada momento la carta
 *   situada en la parte superior, y que sólamente se podrá colocar si es la
 *   siguiente en el orden de la última que se colocó en el palo
 *   correspondiente. Si en la baraja no quedan cartas, entonces se pasan
 *   todas las cartas del montón de descartes a la baraja en el orden
 *   contrario al que se encuentran. El solitario termina cuando no puede
 *   colocarse ninguna carta más en los correspondientes palos. El solitario
 *   tiene éxito si no quedan cartas en la baraja.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 241),
 *   que no está disponible. El programa se escribió a partir de
 *   su enunciado: el libro no da análisis,
 *   con los nombres de funciones que da el libro, y se probó.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución (se encuentra en la página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

#define NCARTAS 40             /* baraja española: 4 palos de 10 cartas */
#define NPALOS 4
#define NUMEROS 10             /* 1..7, sota (8), caballo (9), rey (10) */

typedef struct
{
    int palo;                  /* 0 oros, 1 copas, 2 espadas, 3 bastos */
    int numero;                /* 1..10 en el orden del palo */
} Carta;
typedef Carta TipoElemento;

/* Pila en array (como en los problemas del capítulo 10). cima es el índice
   del elemento de arriba; -1 indica pila vacía. */
typedef struct
{
    int cima;
    TipoElemento A[NCARTAS];
} Pila;

void VaciaP(Pila *P) { P->cima = -1; }
int EsVaciaP(Pila P) { return P.cima == -1; }

void AnadeP(Pila *P, TipoElemento e)
{
    if (P->cima == NCARTAS - 1)
    {
        puts("Pila llena");
        exit(1);
    }
    P->A[++P->cima] = e;
}

TipoElemento PrimeroP(Pila P)
{
    if (EsVaciaP(P))
    {
        puts("Pila vacía");
        exit(1);
    }
    return P.A[P.cima];
}

void BorrarP(Pila *P)
{
    if (EsVaciaP(*P))
    {
        puts("Pila vacía");
        exit(1);
    }
    P->cima--;
}

/* Crea la baraja ordenada y la baraja con Fisher-Yates (cada carta se
   intercambia con una posición al azar de las que quedan por mezclar). */
void Barajar(Pila *Baraja)
{
    Carta c[NCARTAS];
    int i, j;
    Carta aux;
    for (i = 0; i < NCARTAS; i++)
    {
        c[i].palo = i / NUMEROS;
        c[i].numero = i % NUMEROS + 1;
    }
    for (i = NCARTAS - 1; i > 0; i--)
    {
        j = rand() % (i + 1);
        aux = c[i];
        c[i] = c[j];
        c[j] = aux;
    }
    VaciaP(Baraja);
    for (i = 0; i < NCARTAS; i++)
        AnadeP(Baraja, c[i]);
}

/* Lleva a los palos todas las cartas posibles desde la cima de los
   descartes. palos[p] es el número de la última carta colocada en el palo
   p (0 = palo vacío, solo admite el as). Devuelve cuántas se colocaron. */
int LlevarAPalos(Pila *Descartes, int palos[])
{
    int colocadas = 0;
    Carta c;
    while (!EsVaciaP(*Descartes))
    {
        c = PrimeroP(*Descartes);
        if (c.numero != palos[c.palo] + 1)
            break;             /* solo es accesible la de arriba */
        palos[c.palo] = c.numero;
        BorrarP(Descartes);
        colocadas++;
    }
    return colocadas;
}

/* Juega el solitario. Devuelve el número de cartas que quedan sin colocar
   (0 = éxito). */
int Solitario(Pila *Baraja)
{
    Pila Descartes;
    int palos[NPALOS] = {0};
    int i, enPasada;           /* cartas colocadas en la pasada actual */
    VaciaP(&Descartes);
    enPasada = 0;
    for (;;)
    {
        /* se toman dos cartas (o una si solo queda una): la primera queda
           debajo de la segunda en el montón de descartes */
        for (i = 0; i < 2 && !EsVaciaP(*Baraja); i++)
        {
            AnadeP(&Descartes, PrimeroP(*Baraja));
            BorrarP(Baraja);
        }
        enPasada += LlevarAPalos(&Descartes, palos);
        if (EsVaciaP(*Baraja))
        {
            if (EsVaciaP(Descartes))
                return 0;      /* todas colocadas */
            /* una pasada completa sin colocar nada repetiría la misma
               situación: no puede colocarse ninguna carta más */
            if (enPasada == 0)
                break;
            /* los descartes vuelven a la baraja en orden contrario: al
               pasar de pila a pila, la primera descartada queda arriba */
            while (!EsVaciaP(Descartes))
            {
                AnadeP(Baraja, PrimeroP(Descartes));
                BorrarP(&Descartes);
            }
            enPasada = 0;
        }
    }
    return Descartes.cima + 1;
}

int main(void)
{
    unsigned semilla;          /* misma semilla = misma partida */
    Pila Baraja;
    int quedan, exitos = 0, k;
    printf("Semilla para barajar: ");
    if (scanf("%u", &semilla) != 1)
        semilla = 1;
    srand(semilla);
    Barajar(&Baraja);
    quedan = Solitario(&Baraja);
    if (quedan == 0)
        puts("El solitario ha salido.");
    else
        printf("No sale: quedan %d cartas sin colocar.\n", quedan);
    /* AÑADIDO: estadística sobre 1000 partidas para comprobar el programa */
    for (k = 0; k < 1000; k++)
    {
        Barajar(&Baraja);
        if (Solitario(&Baraja) == 0)
            exitos++;
    }
    printf("Salen %d de 1000 partidas más.\n", exitos);
    return 0;
}
