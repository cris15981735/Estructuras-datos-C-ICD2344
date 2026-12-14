/*
 * Problema 17.21 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 422-425
 *
 * Enunciado:
 *   Escribir un programa que represente en memoria una red (un Pert: grafo
 *   dirigido sin ciclos y factor de peso) mediante la matriz de adyacencia
 *   (matriz de pesos) y calcule: • El tiempo tn(v). • El tiempo tl(v). •
 *   Además encuentre las nodos que puedan formar parte de rutas críticas de
 *   la red. (Nota:Ver los problemas de seguimiento resueltos 17.7, 17.8,
 *   17.9.).
 *
 * Análisis (libro): El programa que se presenta se descompone en los
 *   siguientes funciones. • Función leeGrafo, lee los valores de los arcos.
 *   Si se lee -1 indicará que no hay arco. • Función escribeMatriz, se
 *   encarga de escribir la matriz de costes. • Función GradoDeEntrada,
 *   calcula el grado de entrada de cada vértice del grafo. • Función
 *   GradoDeSalida, calcula el grado de salida de cada vértice del grafo. •
 *   Función CalculaTn, calcula los valores de Tn para cada vértice del
 *   grafo de acuerdo con el algoritmo descrito en el ejercicio 17.7. •
 *   Función CalculaTl, calcula los valores de Tl para cada vértice del
 *   grafo de acuerdo con el algoritmo descrito en el ejercicio 17.8. •
 *   Función CalculaNodosRuta, calcula los vértices del grafo que pueden
 *   formar parte de una ruta crítica de acuerdo con el algoritmo descrito
 *   en el ejercicio 17.9.
 *
 * CAMBIO: #include <Cola.h> se sustituye por la cola de la DEPENDENCIA;
 *   void main (void) -> int main(void) con return 0.
 *
 * CORRECCIÓN: en CalculaTl el mínimo debe tomarse sobre Tl[j] - M[i][j]
 *   (tiempo límite del sucesor menos el peso del arco), pero el libro
 *   compara con Tl[i] + M[i][j], asigna Tl[i] - M[i][j] y guarda el
 *   resultado en Tn[i] en vez de Tl[i]. Se corrige a Tl[j] - M[i][j] y
 *   Tl[i] = Minimo.
 *
 * CORRECCIÓN: falta ";" tras CalculaNodosRuta(Tn, Tl).
 *
 * AÑADIDO: el libro pone "..." en los cuerpos de GradosdeEntrada y
 *   GradoDeSalida y solo da los prototipos de LeeGrafo y EscribeMatriz; se
 *   escriben. LeeGrafo lee la matriz n x n por filas (-1 = no hay arco).
 *
 * Prueba (AÑADIDO): la red del problema 17.7 (vértices 1 a 7 numerados aquí
 *   0 a 6) da tn = 0 2 5 3 12 9 15, tl = 0 6 6 3 12 10 15 y nodos con Tn =
 *   Tl: 0 3 4 6, es decir 1, 4, 5 y 7 como en los problemas 17.8 a 17.10.
 *   La matriz de esa red está en red_17_7.txt (AÑADIDO): ejecutar con
 *   ./a.out < red_17_7.txt.
 */
#include <stdio.h>
#include <stdlib.h>
/* CAMBIO: #include <Cola.h> -> cola de la DEPENDENCIA de abajo */
#define Max -1          /* valor que indica "no hay arco" */
#define Infinito 1000
#define n 7

/* DEPENDENCIA AÑADIDA: cola de enteros con dos punteros Frente y Final
   a una lista enlazada
   (capítulo 11); aquí sustituyen al archivo Cola.h del libro. */
typedef struct NodoC
{
    int el;                  /* vértice guardado */
    struct NodoC *sig;       /* siguiente de la cola */
} NodoC;
typedef struct
{
    NodoC *Frente, *Final;   /* primer y último nodo */
} Cola;

void VaciaC(Cola *C) { C->Frente = C->Final = NULL; }
int EsVaciaC(Cola C) { return C.Frente == NULL; }
int PrimeroC(Cola C) { return C.Frente->el; }

void AnadeC(Cola *C, int el)
{
    NodoC *nuevo = (NodoC*)malloc(sizeof(NodoC));   /* nodo nuevo al final */
    nuevo->el = el;
    nuevo->sig = NULL;
    if (C->Frente == NULL)
        C->Frente = nuevo;
    else
        C->Final->sig = nuevo;
    C->Final = nuevo;
}

void BorrarC(Cola *C)
{
    NodoC *aux = C->Frente;   /* nodo que se libera */
    C->Frente = aux->sig;
    if (C->Frente == NULL)
        C->Final = NULL;
    free(aux);
}
/* FIN DEPENDENCIA */


void LeeGrafo(float M[n][n]);
void EscribeMatriz(float M[n][n]);
void GradosdeEntrada (float a[][n], int GradodeEntrada[n])
{
  /*Determina los grados de entrada de cada uno de los vértices del grafo*/
  /* AÑADIDO: el libro pone "..." */
  int i, j;
  for (j = 0; j < n; j++)
  {
    GradodeEntrada[j] = 0;
    for (i = 0; i < n; i++)
      if (a[i][j] != Max)
        GradodeEntrada[j]++;
  }
}

void GradoDeSalida(float M[n][n],int GdS[n])
{
  /*Determina los grados de salida de cada uno de los vértices del grafo*/
  /* AÑADIDO: el libro pone "..." */
  int i, j;
  for (i = 0; i < n; i++)
  {
    GdS[i] = 0;
    for (j = 0; j < n; j++)
      if (M[i][j] != Max)
        GdS[i]++;
  }
}

void CalculaTn(float M[n][n], int Tn[n])
{
   Cola       C;
   int GdE[n], i, j, k, Maximo;
   GradosdeEntrada(M, GdE);
   VaciaC(&C);
   for(i = 0; i < n; i++)
      if (GdE[i] == 0)
      {
          AnadeC(&C, i);
          Tn[i] = 0;
      }
    while (! EsVaciaC(C))
    {
         k=PrimeroC(C);
         BorrarC(&C);
        for( j = 0; j < n; j++)
         if (M[k][j] != Max)
         {
            GdE[j] --;
            if (GdE[j] == 0)
            {
                AnadeC(&C, j);
                Maximo = -1;
                for (i = 0; i < n; i++)
                   if ((M[i][j] != Max) && (Maximo < (Tn[i] + M[i][j])))
                     Maximo = Tn[i] + M[i][j];
                Tn[j]= Maximo;
            }
         }
    }
    printf("\n");
    for (i = 0; i < n; i++)
        printf("%5d",Tn[i]);
    printf(" valores de tn\n");
 }

void CalculaTl(float M[n][n], int Tn[n], int Tl[n])
{
  Cola C;
  int GdS[n],i, j, k, Minimo;
  GradoDeSalida(M, GdS);
    VaciaC(&C);
    for(i = 0; i < n; i++)
    if (GdS[i] == 0)
    {
         AnadeC(&C, i);
         Tl[i] =Tn[i];
    }
  while (! EsVaciaC(C))
  {
      k = PrimeroC(C);
      BorrarC(&C);

     for( i = 0; i < n; i++)
       if (M[i][k] != Max)
         {
            GdS[i] --;
            if (GdS[i] == 0)
            {
              AnadeC(&C, i);
              Minimo = Infinito;
              for (j = 0; j < n; j++)
                if ((M[i][j] != Max) && (Minimo > (Tl[j] - M[i][j])))   /* CORRECCIÓN */
                  Minimo = Tl[j] - M[i][j];   /* CORRECCIÓN: Tl[i] */
              Tl[i] = Minimo;   /* CORRECCIÓN: Tn[i] */
           }
       }
    }
      for (i = 0; i < n; i++)
      printf("%5d",Tl[i]);
    printf(" valores de tl\n");
}

void CalculaNodosRuta(int Tn[n], int Tl[n])
{
   int i;
   printf("nodos con Tn = Tl\n");
   for(i = 0; i < n; i++)
     if (Tl[i] == Tn[i])
       printf("%5d",i);
}

int main(void)   /* CAMBIO: void main (void) */
{
   int   Tn[n],Tl[n];
   float M[n][n];
   LeeGrafo(M);
   EscribeMatriz(M);
   CalculaTn(M, Tn);
   CalculaTl(M, Tn, Tl);
   CalculaNodosRuta(Tn, Tl);   /* CORRECCIÓN: faltaba ; */
   printf("\n");   /* AÑADIDO */
   return 0;       /* CAMBIO */
}

/* AÑADIDO: lee la matriz de pesos por filas; -1 indica que no hay arco */
void LeeGrafo(float M[n][n])
{
    int i, j;
    printf("Matriz de pesos %dx%d por filas (-1 = no hay arco):\n", n, n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (scanf("%f", &M[i][j]) != 1)
                M[i][j] = Max;
}

/* AÑADIDO: escribe la matriz; "-" donde no hay arco */
void EscribeMatriz(float M[n][n])
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            if (M[i][j] == Max)
                printf("    -");
            else
                printf("%5.0f", M[i][j]);
        printf("\n");
    }
}
