/*
 * Problema 17.15 (resuelto) - Capítulo 17, "Problemas básicos"
 * Páginas 414-416
 *
 * Enunciado:
 *   Codificar el algoritmo que realice la ordenación topológica de un grafo
 *   dirigido y sin ciclos.
 *
 * Análisis (libro): En el archivo Cola.h está implementada una cola. Este
 *   archivo es incluido para realizar la ordenación topológica. Se supone
 *   que el grafo viene dado por la matriz de pesos y que entre dos vértices
 *   no existe arco cuando el valor de la entrada de la matriz de pesos es
 *   -100.
 *
 * CAMBIO: #include <Cola.h> (archivo del libro que no se da) se sustituye
 *   por la cola escrita en la DEPENDENCIA; void main (void) -> int
 *   main(void) con return 0.
 *
 * CORRECCIÓN: en PoIterativo "AnadeC(&C, i);" pasa la dirección del puntero
 *   C (que ya es Cola *); se pone "AnadeC(C, i);". También "for( j = 0; j <
 *   n; ++)" no compila; se pone "j++".
 *
 * OBSERVACIÓN: MostrarCola escribe los vértices con printf("%d") sin
 *   separador. Se conserva.
 *
 * AÑADIDO: cuerpos de LeeGrafo (lee arcos "i j peso" hasta -1; donde no hay
 *   arco deja Max) y EscribeMatriz, que el libro deja vacíos.
 *
 * Prueba (AÑADIDO): la red del problema 17.7 (vértices 1 a 7; 0, 8 y 9
 *   quedan aislados) escribe 0189243657, es decir 0 1 8 9 2 4 3 6 5 7: el
 *   orden 1 2 4 3 6 5 7 del 17.7 con los vértices aislados 0, 8 y 9
 *   intercalados según entran en la cola.
 */
#include <stdio.h>
#include <stdlib.h>
/* CAMBIO: #include <Cola.h> -> cola de la DEPENDENCIA de abajo */
#define Max -100
#define n 10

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

void MostrarCola(Cola C);
void PoIterativo (float a[][n], int GradodeEntrada[n], Cola *C);
void LeeGrafo(float a[][n])
{

   /*Lectura de la matriz del grafo*/
   /* AÑADIDO: lee arcos "i j peso" hasta leer -1 */
   int i, j;     /* origen y destino */
   float peso;   /* peso del arco */
   for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
         a[i][j] = Max;
   printf("Arcos (i j peso), -1 para terminar:\n");
   while (scanf("%d", &i) == 1 && i != -1 && scanf("%d %f", &j, &peso) == 2)
      if (i >= 0 && i < n && j >= 0 && j < n)
         a[i][j] = peso;
}

void EscribeMatriz(float a[][n])
{
     /*Escribe la matriz de pesos del grafo*/
     /* AÑADIDO: "-" donde no hay arco */
     int i, j;
     for (i = 0; i < n; i++)
     {
        for (j = 0; j < n; j++)
           if (a[i][j] == Max)
              printf("    -");
           else
              printf("%5.1f", a[i][j]);
        printf("\n");
     }
}

void GradosdeEntrada (float a[][n], int GradodeEntrada[n])
{
  /*Determina los grados de entrada de cada uno de los vértices del grafo*/
  int i, j;
  for(j = 0; j < n; j++)
  {
  GradodeEntrada[j] = 0;
  for (i = 0;i < n; i++)
  if (a[i][j] != Max)
     GradodeEntrada[j]++;
  }
}

void PoIterativo (float a[][n], int GradodeEntrada[n], Cola *C)
{
   /*Realiza la ordenación topológica iterativamente*/
   Cola C1;
   int i,j;
   VaciaC(&C1);
   VaciaC(C);
   for (i = 0; i < n; i++)
     if (GradodeEntrada[i] == 0)
         AnadeC(&C1, i);
   while (! EsVaciaC(C1))
   {
      i = PrimeroC(C1);
       BorrarC(&C1);
       AnadeC(C, i);   /* CORRECCIÓN: AnadeC(&C, i); */
      for( j = 0; j < n; j++)   /* CORRECCIÓN: ++) */
        if (a[i][j] != Max)
         if (GradodeEntrada[j] != 0)
         {
            GradodeEntrada[j]--;
            if (GradodeEntrada[j] == 0)
              AnadeC(&C1, j);
         }
 }
}

void MostrarCola(Cola C)
{
  int i;
  while (! EsVaciaC(C))
  {
    i = PrimeroC(C );

        BorrarC(&C);
        printf("%d",i);
    }
}

int main(void)   /* CAMBIO: void main (void) */
{
    int GradodeEntrada[n];
    float a[n][n];
    Cola C;
    LeeGrafo(a);
    EscribeMatriz(a);
    printf(" Comienza PO\n");
    GradosdeEntrada(a, GradodeEntrada);
    PoIterativo(a, GradodeEntrada, &C);
    MostrarCola(C);
    printf(" final de Ordenación topológica\n");
    return 0;   /* CAMBIO */
}
