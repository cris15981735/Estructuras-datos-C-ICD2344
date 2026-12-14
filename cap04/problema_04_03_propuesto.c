/*
 * Problema 4.3 (propuesto) - Capítulo 4, "Problemas propuestos"
 * Página 94
 *
 * Enunciado:
 *   Sea A una matriz cuadrada de n x n elementos, el determinante de A se
 *   puede definir de manera recursiva:
 *   Si n = 1 entonces Deter(A)= A(1,1). Si n > 1, el determinante es la suma
 *   alternada de productos de los elementos de una fila o columna elegida al
 *   azar por sus menores complementarios. A su vez, los menores
 *   complementarios son los determinantes de orden n-1 obtenidos al suprimir
 *   la fila y columna en la que se encuentra el elemento. Se puede expresar:
 *      Det(A) = SUMA(i=1..n) (-1)^(i+j) * A(i,j) * Det(Menor(A(i,j)))   para todo j
 *   Escribir un programa que tenga como entrada los elementos de la matriz
 *   A, y tenga como salida la matriz A y el determinante de A. Eligiendo la
 *   columna 1 para calcular el determinante.
 *
 * Problema propuesto: el libro no da solución. Solo se transcribe el enunciado.
 */

int main(void)
{
    return 0;
}
