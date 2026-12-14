/*
 * Problema 17.7 (resuelto) - Capítulo 17, "Problemas resueltos básicos"
 * Páginas 406-407
 *
 * Enunciado (enunciado reescrito):
 *   Dada la siguiente red: Se pide encontrar una ordenación topológica.
 *   [Figura transcrita, red con pesos:]
 *   1->2 (2), 1->3 (3), 1->4 (3), 4->3 (2), 2->5 (6), 2->7 (8),
 *   3->6 (4), 4->5 (9), 6->5 (2), 5->7 (3), 6->7 (1)
 *
 * El libro no da código C para este problema: la solución es una traza o desarrollo en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: la red de la figura (página 406) se transcribe; la
 *   usan también los problemas 17.8 a 17.10 y 17.21.
 *
 * AÑADIDO: la tabla se comprobó a mano y con el programa del problema 17.15.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * Aplicando el algoritmo de la ordenación topológica a la red:
 *
 *             GRADOS DE ENTRADA
 * Paso   1  2  3  4  5  6  7    Cola   Salida
 * 0      0  1  2  1  3  1  3    1
 * 1      X  0  1  0  3  1  3    2,4    1
 * 2      X  X  1  0  2  1  2    4      1,2
 * 3      X  X  0  X  1  1  2    3      1,2,4
 * 4      X  X  X  X  1  0  2    6      1,2,4,3
 * 5      X  X  X  X  0  X  1    5      1,2,4,3,6
 * 6      X  X  X  X  X  X  0    7      1,2,4,3,6,5
 * 7      X  X  X  X  X  X  X    X      1,2,4,3,6,5,7
 *
 * Una ordenación topológica es:
 * [Figura] 1 -> 2 -> 4 -> 3 -> 6 -> 5 -> 7
 */

int main(void)
{
    return 0;
}
