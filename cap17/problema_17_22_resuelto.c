/*
 * Problema 17.22 (resuelto) - Capítulo 17, "Problemas avanzados"
 * Páginas 425-428
 *
 * Enunciado:
 *   Se quiere cablear con fibra todas las 10 ciudades de una provincia; para
 *   tal fin se dispone de un archivo llamado arcos.dat de texto, en el que
 *   figuran las conexiones entre las ciudades y los metros de cable de fibra
 *   óptica necesario para unirlas. En cada línea figura una serie de números
 *   con el siguiente significado: cada tres números, los dos primeros
 *   indican dos ciudades y el tercero los metros de cable necesarios para
 *   unirlas. El objetivo es gastar la menor cantidad posible de cable, de
 *   tal modo que queden todas las ciudades unidades por cable óptico. Se
 *   pide realizar un programa que genere el grafo (mediante listas de
 *   adyacencia), y posteriormente obtenga en la salida, las ciudades que se
 *   han de unir y los metros de cable utilizados para conseguir el objetivo
 *   anterior.
 *
 * Análisis (libro): Por las condiciones del problema, se debe unir todas
 *   las ciudades para que se puedan comunicar entre ellas a un coste
 *   mínimo; es decir con el menor número de metros. Es un problema de árbol
 *   de recubrimiento de coste mínimo, cuya solución viene dada por el
 *   algoritmo de Kruskal o de Prim. Se elige Kruskal. La solución se
 *   estructura de la siguiente forma: • La función grafovacio crea el grafo
 *   vacío, implementado con una array de vértices de tal manera que cada
 *   entrada del array es una lista en la que figuran los vértices
 *   adyacentes y el coste de sus arcos. • La función insertarenlista
 *   inserta en un lista enlazada un nodo. • La función creargrafo lee el
 *   grafo del fichero y crea la estructura de datos que representa el
 *   grafo. • La función ordenar almacena todos los arcos del grafo en un
 *   array de arcos los ordena crecientemente por el método del montículo
 *   implementado mediante la funcion monton que a su vez usa la función
 *   hundir, la explicación del fun• cionamiento de estas funciones puede
 *   consultarse en el capítulo de ordenación. • La función nohayarcos
 *   decide cuando se han terminado los arcos del grafo. • La función
 *   eliminar elimina la arista mas corta del array de aristas y nos dice la
 *   arista y su peso. • La función inicializar se encarga de inicializar n
 *   conjuntos a un sólo vértice. Estos conjuntos se representan mediante un
 *   array de padres. El padre no apunta a su hijo, sino que es el hijo el
 *   que apunta a su padre. El nodo raíz apunta a -1, no tiene padre. Cada
 *   nodo esta en un árbol que se identifica por el nodo raíz. • La función
 *   encontrar decide si dos vértices se encuentran en un mismo conjunto y
 *   en caso de que no lo esté, fusiona los conjuntos, cambiando el padre de
 *   la raíz de uno de ellos. • La función Kruskal implementa elo algoritmo
 *   usando para almacenar las componentes conexas los árboles descritos
 *   anteriormente. • La función main se encarga de llamar a las distintas
 *   funciones.
 *
 * CORRECCIÓN: Arista, registrokruskal y Tipokruskal se declaran como
 *   "struct X" y se usan como X (estilo C++); se pasan a typedef.
 *
 * CORRECCIÓN: Tipokruskal guarda los arcos en arcos[n] (10), pero el grafo
 *   de 10 ciudades puede tener muchos más arcos y ordenar escribe fuera del
 *   array. Se amplía a arcos[n*n].
 *
 * CORRECCIÓN: en kruskal "int p[n],i=-1,n;" vuelve a declarar n, que es una
 *   macro (no compila); se quita ",n". También falta declarar m (coste de
 *   la arista eliminada).
 *
 * CAMBIO: fopen con "rt" -> "r"; se comprueba que fscanf lee los 3 números
 *   (con un archivo mal formado el bucle con feof no terminaba); void main
 *   (void) -> int main(void) con return 0.
 *
 * OBSERVACIÓN: si se acaban los arcos (grafo no conexo), kruskal llama
 *   igualmente a encontrar con la arista anterior (o sin inicializar si no
 *   había ninguna). Se conserva.
 *
 * OBSERVACIÓN: la salida "Metros:%d%d =%d" escribe las dos ciudades pegadas
 *   ("Metros:47 =100" es la arista 4-7). Se conserva.
 *
 * AÑADIDO: cuerpo de monton (el libro lo deja vacío y remite al capítulo de
 *   ordenación), con su función hundir, ordenando por coste creciente.
 *
 * AÑADIDO: archivo arcos.dat de prueba con el grafo del problema 17.11
 *   (H=0, J=1, K=2, L=3, R=4, Z=5, W=6, Y=7, T=8) más la ciudad 9 unida a
 *   T, con los costes multiplicados por 100. Ejecutar desde la carpeta
 *   cap17. Resultado: 9 arcos y 2300 metros (16 + 7 = 23 del problema
 *   17.20, por 100).
 */
#include <stdio.h>
#include <stdlib.h>
#define Infinito 1000
#define n 10
#define True 1
#define False 0
typedef struct Arista   /* CORRECCIÓN: typedef */
{
   int x,y;         /* ciudades que une */
} Arista;
typedef struct Nodo
{
    int v, valor;
    struct Nodo* sig;
}Lista;
typedef struct registrokruskal   /* CORRECCIÓN: typedef */
{
     Arista a;        /* arista */
     int coste;       /* metros de cable */
} registrokruskal;
typedef struct Tipokruskal   /* CORRECCIÓN: typedef */
{
   int conteo;                    /* índice del último arco */
   registrokruskal arcos[n*n];    /* CORRECCIÓN: arcos[n] */
} Tipokruskal;

Lista *g[n];
void grafovacio ()
{ /*vacía el grafo g*/
   int i;
   for(i=0;i<n;i++)
    (g[i]) = NULL;
}

void insertarenlista (Lista **l,int x, int coste)
{                  /*inserta un nodo como primer elemento de la lista*/
  Lista *nuevo;
  nuevo=(Lista*)malloc(sizeof (Lista));
  nuevo->v = x;
  nuevo->valor= coste;
  nuevo->sig = *l;
  *l = nuevo ;
}

 void creargrafo()
 {
   FILE *f;
   int a1, a2, coste;
   if ((f=fopen("arcos.dat","r"))==NULL)
   { printf(" error en archivo texto");
       exit(1);
   }
     while (!feof(f))
     {
        if (fscanf(f,"%d %d %d ",&a1, &a2,&coste) != 3)   /* CAMBIO */
          break;
        insertarenlista(&g[a1],a2,coste);
     }
     fclose(f);
}
/* AÑADIDO: hunde el elemento i en el montículo a->arcos[0..ult] (máximo
   arriba) para la ordenación por montón; el libro la nombra sin darla */
void hundir(Tipokruskal *a, int i, int ult)
{
  int hijo;               /* hijo mayor de i */
  registrokruskal aux;    /* para intercambiar */
  while (2 * i + 1 <= ult)
  {
    hijo = 2 * i + 1;
    if (hijo < ult && a->arcos[hijo + 1].coste > a->arcos[hijo].coste)
      hijo++;
    if (a->arcos[i].coste >= a->arcos[hijo].coste)
      break;
    aux = a->arcos[i]; a->arcos[i] = a->arcos[hijo]; a->arcos[hijo] = aux;
    i = hijo;
  }
}

void monton ( Tipokruskal *a)
{ /* ordena por el método de ordenación del montón*/
  /* AÑADIDO: el libro deja el cuerpo vacío */
  int i;                  /* último índice de la parte sin ordenar */
  registrokruskal aux;    /* para intercambiar */
  for (i = a->conteo / 2; i >= 0; i--)
    hundir(a, i, a->conteo);
  for (i = a->conteo; i > 0; i--)
  {
    aux = a->arcos[0]; a->arcos[0] = a->arcos[i]; a->arcos[i] = aux;
    hundir(a, 0, i - 1);
  }
}

void ordenar (Tipokruskal *conjuntoarcos)
{
 int i,c;
 Lista *l;
 conjuntoarcos->conteo = -1;
 for (i=0;i<n;i++)

      if (g[i] !=NULL)
      {
         l = g[i];
         while (l !=NULL)
          {
              conjuntoarcos->conteo++; c=conjuntoarcos->conteo;
              conjuntoarcos->arcos[c].a.x = i;
              conjuntoarcos->arcos[c].a.y = l->v;
              conjuntoarcos->arcos[c].coste=l->valor;
              l= l->sig;
            }
        }
    monton(conjuntoarcos);
}

 int nohayarcos ( Tipokruskal t)
 {              /* Decide si el grafo está vacío*/
   return ( t.conteo == -1);
 }

 void eliminar ( Tipokruskal *t, Arista *a, int *m)
 {             /* elimina de la lista de arcos el primero*/
   int i;
   *a = t->arcos[0].a; *m = t->arcos[0].coste;
    for (i = 0;i< t->conteo;i++)
      t->arcos[i] = t->arcos[i+1];
    t->conteo--;
}

void inicializar(int p[n])
{
int i;
for (i = 0 ;i<n;i++)
  p[i] = -1 ;
}

int encontrar (int p[n],int x,int y)
{
while (p[x] >-1 ) x = p[x];
while (p[y] >-1 ) y = p[y];
  if (x!=y)
  {
      p[y]=x; return(True);
  }
    else
      return(False);
}

 void kruskal ( Tipokruskal *arbol, int *hay)
 {
    int p[n],i=-1;   /* CORRECCIÓN: int p[n],i=-1,n; */
   int m;           /* CORRECCIÓN: m no estaba declarada */
    Arista a;
    Tipokruskal conjuntoarcos;

    inicializar(p);
    /*t inicialmente no tiene arcos y p son solo los vértices*/
    ordenar ( &conjuntoarcos);
    /*ordenar el grafo g por coste de las aristas en conjuntoarcos*/
    *hay = True;
    while (i < n - 2)
    {
      if (nohayarcos(conjuntoarcos))
        {
          *hay = False;
           i = n;
      }
      else
          eliminar(&conjuntoarcos, &a, &m);
      if (encontrar(p,a.x, a.y))
      { /*Obtiene el número de componente donde se encuentra el vértice v*/
          i++;
          arbol->arcos[i].a = a;
          arbol->arcos[i].coste = m;
          arbol->conteo = i;
        }
    }
}

int main(void)   /* CAMBIO: void main (void) */
{
   int i,hay, cos;
  Tipokruskal t; creargrafo ();
                    /*el grafo es no dirigido, pero a efectos del problema solo se pone un arco*/
  kruskal ( &t, &hay);
                    /*Salida de resultados */
    if (hay)
    {
        cos = 0;
        for (i =0;i<=t.conteo;i++)
        {
          printf("Metros:%d%d =%d\n",t.arcos[i].a.x,t.arcos[i].a.y,t.arcos[i].coste);
          cos +=t.arcos[i].coste;
      }
        printf("Metros totales = %d\n", cos);
}
  else
    printf("No hay arbol. El grafo no es conexo");
  printf("\n");   /* AÑADIDO */
  return 0;        /* CAMBIO */
 }
