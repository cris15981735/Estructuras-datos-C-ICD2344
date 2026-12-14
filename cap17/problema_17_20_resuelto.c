/*
 * Problema 17.20 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 420-422
 *
 * Enunciado:
 *   Codificar algoritmo de Kruskal.
 *
 * Análisis (libro): Se supone que en el archivo Conj.h se encuentra una
 *   implementación de Conjuntos que sirve para almacenar las distintas
 *   componentes conexas el grafo. En este archivo se define el tipo
 *   Conjunto y las funciones void VaciaConj(Conjunto *C) que vacía un
 *   conjunto C;la función void UnionConj(Conjunto C1, Conjunto C2, Conjunto
 *   &C3) une los conjuntos C1 y C2 en C3; la función int PerteneceConj(int
 *   v, Conjunto C) que decide si el vértice v está en el conjunto C; la
 *   función void AnadeConj(int v, Conjunto *C) añade el vértice v al
 *   conjunto C. El resto del programa se estructura de la siguiente forma:
 *   la función OrdenaQuickSort ordena las aristas del grafo en orden
 *   creciente. Estas aristas son almacenadas en una lista de aristas del
 *   grafo; la función Inicializar se encarga de inicializar la lista de
 *   aristas del grafo, tomándola de la matriz de pesos y posteriormente
 *   llama a la función OrdenaQuickSort para ordenarlas crecientemente; La
 *   función Combina combina dos componentes conexas del grafo; la función
 *   NumComponConexa decide la componente conexa en la que se encuentra un
 *   vértice; la función Kruskal aplica el algoritmo de Kruscal descrito en
 *   la teoría; la función LeerGrafo lee los arcos del grafo que no tienen
 *   valor infinito.
 *
 * CAMBIO: #include <Conj.h> se sustituye por una implementación de Conjunto
 *   (DEPENDENCIA).
 *
 * CORRECCIÓN: "struct Arco" se usa como Arco (estilo C++); se pasa a
 *   typedef.
 *
 * CORRECCIÓN: en Combina se une Cx[Cu] consigo mismo (UnionConj(Cx[Cu],
 *   Cx[Cu], &Caux)); debe ser Cx[Cu] con Cx[Cv]. Con el error se pierden
 *   los vértices de Cv y el algoritmo acepta aristas que forman ciclos.
 *
 * CORRECCIÓN: en Kruskal K empieza en 0 y se incrementa antes de usarse,
 *   así que nunca se mira la arista más barata ListArcos[0]; se inicia K =
 *   -1. Además Kn empieza en -1 y se usa T[Kn] antes de incrementarlo
 *   (escribe en T[-1]); se incrementa antes.
 *
 * OBSERVACIÓN: si el grafo no es conexo, Kruskal sigue leyendo ListArcos
 *   más allá de los Ka arcos válidos. Se conserva (la prueba usa un grafo
 *   conexo).
 *
 * AÑADIDO: OrdenaQuickSort (solo se da su prototipo), LeerGrafo (descrita
 *   en el análisis pero no escrita; lee aristas "u v coste" hasta -1) y
 *   main.
 *
 * Prueba (AÑADIDO): el grafo del problema 17.11 (H=0, J=1, K=2, L=3, R=4,
 *   Z=5, W=6, Y=7, T=8) más el vértice 9 unido a T con coste 7 para llegar
 *   a n = 10 vértices. Coste mínimo: 16 del 17.11/17.12 + 7 = 23.
 */
#include <stdio.h>   /* AÑADIDO */
/* CAMBIO: #include <Conj.h> (archivo del libro que no se da) se sustituye
   por la DEPENDENCIA siguiente. */
#define Infinito 1000   /* peso que indica "no hay arista" */
#define n 10
#define True 1
#define False 0

/* DEPENDENCIA AÑADIDA: Conjunto con array lógico y las funciones que el
   análisis describe para Conj.h. */
typedef struct
{
    int e[n];   /* e[i] es True si el vértice i pertenece al conjunto */
} Conjunto;

void VaciaConj(Conjunto *C)
{
    int i;
    for (i = 0; i < n; i++)
        C->e[i] = False;
}
void UnionConj(Conjunto C1, Conjunto C2, Conjunto *C3)
{
    int i;
    for (i = 0; i < n; i++)
        C3->e[i] = C1.e[i] || C2.e[i];
}
int PerteneceConj(int v, Conjunto C) { return C.e[v]; }
void AnadeConj(int v, Conjunto *C) { C->e[v] = True; }
/* FIN DEPENDENCIA */
typedef struct Arco   /* CORRECCIÓN: typedef */
{
   int u, v;       /* extremos de la arista */
   float Coste;    /* peso */
} Arco;

void OrdenaQuickSort( Arco Lars[n*n], int iz, int de); /* ordena los arcos */
void Inicializar(float C[n][n],Arco T[n*n],int *Ka)
{
          /*De la matriz de costes, obtiene los arcos en orden ascendente de peso*/
   int i,j;
          /*Primero son almacenados los arcos. Para después ordenar según el coste*/
  *Ka =-1;
  for ( i = 0; i < n; i++)
     for (j = 0; j < n; j++)
     if (C[i][j] != Infinito)                               /* arco <i,j> */
      {
        (*Ka) ++;
        T[*Ka].u = i;
        T[*Ka].v = j;
        T[*Ka].Coste = C[i][j];
      }
   OrdenaQuickSort(T,0, *Ka);
}

void Combina(int Cu, int Cv , Conjunto Cx[n])
{
  /*Une las componentes conexas Cu, Cv. La unión queda en la posición Cu;
  la componente de la posición Cv queda vacía*/
 Conjunto Caux;

  UnionConj(Cx[Cu], Cx[Cv],&Caux);   /* CORRECCIÓN: Cx[Cu], Cx[Cu] */
  Cx[Cu] = Caux;
  VaciaConj(&Cx[Cv]);
}

int NumComponConexa(int v, Conjunto Cx[n])
{
         /*Obtiene el número de componente donde se encuentra el vértice v*/
  int Nc, Comx;
         /* El número de componentes es n, aunque puede haber componentes vacías*/
  Nc = -1;
  Comx = False;
  while ((Nc < n - 1) && (! Comx))
  {
     Nc ++ ;
     Comx = PerteneceConj(v, Cx[Nc]);
  }
  if (Comx)
    return( Nc);
  else
    return(n);
}

  void Kruskal(float C[n][n], Arco T[n*n], float *Ct)
  {
     Arco ListArcos[n*n],Min_Ar;
     Conjunto CompConx[n];
     int v, C_u, C_v, Comp_n;
     int Kn, Ka, K;
     Kn = -1;                                           /* Número de arcos en T */
     *Ct = 0;                                     /*Coste del árbol de expansión */
     Inicializar(C, ListArcos, &Ka);
               /*obtiene los Ka arcos en orden creciente de costes*/
     for (v = 0; v < n; v ++)
     {
       VaciaConj(&(CompConx[v]));
       AnadeConj(v, &(CompConx[v]));
     }
              /*Obtiene los n componentes conexos iniciales, con cada vértice*/
     Comp_n = n - 1;                                      /*Número de componentes conexas*/
     K = -1;   /* CORRECCIÓN: K = 0; */
     while (Comp_n > 0)
     {
         K ++;
         Min_Ar = ListArcos[K];                                    /* Arco mínimo actual */
         C_u = NumComponConexa(Min_Ar.u, CompConx);
                             /*Componente donde se encuentra el vértice u del arco mínimo*/
         C_v = NumComponConexa(Min_Ar.v, CompConx);
         if (C_u != C_v)                              /*Conecta dos componentes distintos*/
          {
            (*Ct) += Min_Ar.Coste;
            printf("Arco %d X %d ", Min_Ar.u, Min_Ar.v);
            Combina(C_u, C_v, CompConx);

                               /*Une componentes u y v.Nueva componente queda en u*/
             Comp_n --;
             Kn ++;   /* CORRECCIÓN: se incrementa antes de usar T[Kn] */
             T[Kn] = Min_Ar;
       }
   }
}

/* AÑADIDO: ordena Lars[iz..de] por coste creciente (quicksort) */
void OrdenaQuickSort(Arco Lars[n*n], int iz, int de)
{
    int i = iz, j = de;          /* índices que se cruzan */
    float pivote;                /* coste central */
    Arco aux;                    /* para intercambiar */
    if (iz >= de)
        return;
    pivote = Lars[(iz + de) / 2].Coste;
    while (i <= j)
    {
        while (Lars[i].Coste < pivote) i++;
        while (Lars[j].Coste > pivote) j--;
        if (i <= j)
        {
            aux = Lars[i]; Lars[i] = Lars[j]; Lars[j] = aux;
            i++; j--;
        }
    }
    OrdenaQuickSort(Lars, iz, j);
    OrdenaQuickSort(Lars, i, de);
}

/* AÑADIDO: lee aristas "u v coste" hasta -1; el resto queda Infinito */
void LeerGrafo(float C[n][n])
{
    int u, v;      /* extremos */
    float coste;   /* peso */
    for (u = 0; u < n; u++)
        for (v = 0; v < n; v++)
            C[u][v] = Infinito;
    printf("Aristas (u v coste), -1 para terminar:\n");
    while (scanf("%d", &u) == 1 && u != -1 && scanf("%d %f", &v, &coste) == 2)
        if (u >= 0 && u < n && v >= 0 && v < n)
            C[u][v] = C[v][u] = coste;
}

/* AÑADIDO: main de prueba */
int main(void)
{
    float C[n][n];    /* matriz de costes */
    Arco T[n*n];      /* aristas del árbol */
    float Ct;         /* coste del árbol */
    LeerGrafo(C);
    Kruskal(C, T, &Ct);
    printf("\nCoste del árbol: %.0f\n", Ct);
    return 0;
}
