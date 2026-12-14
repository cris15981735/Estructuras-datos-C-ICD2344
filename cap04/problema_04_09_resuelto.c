/*
 * Problema 4.9 (resuelto) - Capítulo 4, "Problemas avanzados"
 * Páginas 76-79
 *
 * Enunciado:
 *   El celebre presidiario Señor S quiere fugarse de la cárcel de
 *   Carabanchel, por el sistema de alcantarillado, pero tiene dos problemas:
 *   • El diámetro de la bola que arrastra es de 50 cm y resulta ser
 *     demasiado grande para pasar por algunos pasillos.
 *   • Los pasillos que comunican unas alcantarillas con otras tienen
 *     demasiada pendiente y sólo puede circular por ellos en un sentido.
 *   Ha conseguido hacerse con los planos que le indican el diámetro de
 *   salida de las alcantarillas, así como el diámetro de los pasillos y el
 *   sentido de la pendiente que lo conectan.
 *   Suponer que:
 *   • El Número de alcantarillas es n.
 *   • El Señor S se encuentra inicialmente en la alcantarilla 0 (dentro de
 *     la prisión).
 *   • Todas las alcantarillas (excepto la 0) tienen su salida fuera de la
 *     prisión si bien puede que sean demasiado "estrechas" para sacar la
 *     bola fuera.
 *   • Se puede pasar de un pasillo a otro a través de las alcantarillas
 *     "estrechas" aunque a través de dichas alcantarillas no se pueda salir
 *     al exterior.
 *   • Todos los pasillos tienen un diámetro si bien éste puede ser
 *     demasiado "estrecho" para poder pasar con la bola.
 *   Escribir:
 *   • Una función para generar aleatoriamente los diámetros de los túneles
 *     del alcantarillado así como los diámetros de salida de las distintas
 *     alcantarillas. (Tenga en cuenta que si se puede ir de la alcantarilla
 *     i a la j por el túnel, entonces no se puede ir por el túnel desde j
 *     hasta i)
 *   • Una función de Backtracking que resuelva el problema del Señor S.
 *   • Una función para escribir en pantalla el sistema de conexiones y otro
 *     procedimiento para escribir una posible solución.
 *
 * Cambios de portabilidad respecto al libro:
 *   - randomize() y random(k) -> srand(time(NULL)) y rand() % k.
 *   - Se elimina una segunda línea "randomize;" (sin paréntesis no hace nada).
 *   - void main(void) -> int main(void); funciones sin parámetros con (void).
 * Correcciones:
 *   - "Solucion Solu" y "Conjunto *Visitados" sin struct (C++): se añade struct.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define n 5             /* número de alcantarillas */
#define True 1
#define False 0
#define Dbola 50        /* diámetro de la bola (cm) */
#define Minfinito -10   /* "menos infinito": no hay paso en ese sentido */

/* Camino en curso: Sol[0..np] son las alcantarillas recorridas. */
struct Solucion
{
    int np, Sol[n];
};

/* DEPENDENCIA: el libro no incluye la implementación de conjuntos. Se
   incluye una mínima: bit j = 1 si la alcantarilla j ya fue visitada. */
struct Conjunto
{
    int bits;
};
void VaciaConj(struct Conjunto *C) { C->bits = 0; }
int PerteneceConj(int j, struct Conjunto C) { return (C.bits >> j) & 1; }
void AnadeConj(int j, struct Conjunto *C) { C->bits |= 1 << j; }
void BorraConj(int j, struct Conjunto *C) { C->bits &= ~(1 << j); }
/* FIN DEPENDENCIA */

int a[n][n];   /* a[i][j] = diámetro del túnel de i a j, o Minfinito */
int ds[n];     /* diámetro de salida al exterior de cada alcantarilla */
struct Solucion Solu;

/* Genera diámetros aleatorios entre 40 y 69. Primero llena el triángulo
   inferior (j < i); luego, al azar, pasa cada túnel al sentido contrario,
   para que entre i y j solo haya paso en un sentido. */
void Inicializa(void)
{
    int i, j;
    int x;     /* 0 o 1 al azar: si vale 1 se invierte el sentido */
    int aux;   /* temporal para el intercambio */

    srand((unsigned) time(NULL));   /* CAMBIO: antes randomize() */
    for (i = 0; i < n; i++)
    {
        ds[i] = 40 + rand() % 30;   /* CAMBIO: antes random(30) */
        for (j = 0; j < i; j++)
            a[i][j] = 40 + rand() % 30;
        for (j = i; j < n; j++)
            a[i][j] = Minfinito;
    }
    /* CAMBIO: aquí el libro tenía "randomize;", que no hace nada */
    for (i = n - 1; i >= 0; i--)
        for (j = 0; j < i; j++)
        {
            x = rand() % 2;
            switch (x)
            {
            case 1:
                aux = a[i][j];
                a[i][j] = a[j][i];
                a[j][i] = aux;
            }
        }
    Solu.np = 0;
    ds[0] = 0;   /* por la alcantarilla 0 no se puede salir */
}

/* Primera fila: índices (-1 = columna del diámetro de salida).
   Cada fila i: ds[i] y los túneles que salen de i (0 = sin túnel). */
void EscribeDatos(void)
{
    int i, j;
    for (i = -1; i < n; i++)
        printf("%5d", i);
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%5d", ds[i]);
        for (j = 0; j < n; j++)
            if (a[i][j] != Minfinito)
                printf("%5d", a[i][j]);
            else
                printf("%5d", 0);
        printf("\n\n");
    }
}

/* Backtracking (una solución): desde la alcantarilla i prueba ir a cada j
   por un túnel que exista, sea lo bastante ancho y lleve a una alcantarilla
   no visitada (evita ciclos). Si la salida de j deja pasar la bola, termina. */
void Recursivo(int i, int *Encontrado, struct Conjunto *Visitados)
{
    int j = 0;   /* alcantarilla destino que se prueba */
    do
    {
        if ((a[i][j] != Minfinito) && (a[i][j] >= Dbola) && (!PerteneceConj(j, *Visitados)))
        {
            AnadeConj(j, Visitados);
            Solu.np++;
            Solu.Sol[Solu.np] = j;
            if (ds[j] >= Dbola)
                *Encontrado = True;   /* sale por j */
            else
            {
                Recursivo(j, Encontrado, Visitados);
                if (!(*Encontrado))
                {
                    BorraConj(j, Visitados);   /* vuelta atrás */
                    Solu.np--;
                }
            }
        }
        j++;
    } while (!((j == n) || *Encontrado));
}

/* Escribe cada alcantarilla del camino y el diámetro del túnel usado. */
void SolucionEncontrada(void)
{
    int i;
    printf("solución\n");
    for (i = 1; i <= Solu.np; i++)
        printf("%5d %5d\n", Solu.Sol[i], a[Solu.Sol[i - 1]][Solu.Sol[i]]);
    printf("\n");
}

int main(void)   /* CAMBIO: antes void main(void) */
{
    struct Conjunto Visitados;   /* alcantarillas ya recorridas */
    int Encontrado;              /* True cuando se halla una salida */

    Inicializa();
    EscribeDatos();
    Solu.np = 0;
    Solu.Sol[Solu.np] = 0;   /* el camino empieza en la alcantarilla 0 */
    VaciaConj(&Visitados);
    AnadeConj(0, &Visitados);
    Encontrado = False;
    Recursivo(0, &Encontrado, &Visitados);
    if (Encontrado)
        SolucionEncontrada();
    else
        printf("no hay solución\n");
    return 0;
}
