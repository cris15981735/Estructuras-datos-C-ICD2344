/*
 * Problema 6.4 (resuelto) - Capítulo 6, "Problemas básicos"
 * Páginas 133-134
 *
 * Enunciado:
 *   Realizar un pseudocódigo que describa el proceso de ordenación por
 *   mezcla equilibrada múltiple.
 *
 * El libro no da código C para este problema: la solución es un pseudocódigo.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * procedimiento OrdenaciónMezclaEquilibrada(E cadena: nombrearch)
 *
 *      inicio
 *        / * asignar a todos los archivos auxiliares, representados en el array a, un nombre
 *            de archivo en disco
 *        * /
 *        asignartodos(a)
 *        primeroentrada ← 1
 *        primerosalida ← totalentrada + 1
 *        numsecuenciasdistribuídas ← 0
 *        partir(nombrearch, a, primeroentrada, numsecuenciasdistribuídas)
 *        / * parte el fichero inicial entre los de entrada y devuelve el número de secuencias
 *        distribuídas * /
 *        mientras numsecuenciasdistribuídas > 1 hacer
 *           numsecuenciasdistribuídas ← 0
 *
 *            / * mezcla los archivos de entrada, elementos del array a que van desde el
 *               primeroentrada hasta primeroentrada + totalentrada - 1, en los archivos
 *               de salida, que también son elementos del array a, pero desde primerosalida
 *               a primerosalida + totalentrada - 1. Devuelve el número de secuencias
 *               distribuídas * /
 *
 *          mezclar(a, primeroentrada, primerosalida, numsecuenciasdistribuídas)
 *          intercambiar(primeroentrada, primerosalida)
 *        fin_mientras
 *        <Borrar el archivo inicial>
 *        <Renombrar el archivo auxiliar a[primeroentrada] como el inicial, puesto que al
 *        salir del bucle mientras se intercambió el primerosalida con el primeroentrada>
 *        <Borrar los archivos auxiliares>
 *      fin_procedimiento
 */

int main(void)
{
    return 0;
}
