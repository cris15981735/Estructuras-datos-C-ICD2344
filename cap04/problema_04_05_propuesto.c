/*
 * Problema 4.5 (propuesto) - Capítulo 4, "Problemas propuestos"
 * Página 95
 *
 * Enunciado:
 *   Leer un número entero positivo n < 10. Calcular el desarrollo del
 *   polinomio (x + 1)^n. Imprimir cada potencia x^2 en la forma [TODO:
 *   símbolo que no se imprime en el libro (página 95)].
 *   Sugerencia:
 *      (x + 1)^n = C(n,n)x^n + C(n,n-1)x^(n-1) + C(n,n-2)x^(n-2) + ... + C(n,2)x^2 + C(n,1)x^1 + C(n,0)x^0
 *   donde C(n,n) y C(n,0) son 1 para cualquier valor de n. La relación de
 *   recurrencia de los coeficientes binomiales es:
 *      C(n, 0) = 1
 *      C(n, n) = 1
 *      C(n, k) = C(n-1, k-1) + C(n-1, k)
 *
 * Problema propuesto: el libro no da solución. Solo se transcribe el enunciado.
 */

int main(void)
{
    return 0;
}
