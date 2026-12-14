/*
 * Problema 7.6 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Páginas 157-158
 *
 * Enunciado:
 *   Construir el TAD Vector como colección de elementos de un mismo tipo a
 *   los que se accede mediante un índice entero, entre el rango Comienzo,
 *   Final con las operaciones Crear, Existe, Asignar y Valor.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Los constructores serán Crear y Asignar. El primero de ellos crea el vector vacío en los límites indicados, y el segundo
 * asigna a una posicion de un vector un elemento. La operación existe, nos indicará si una posición del vector, tiene alma-
 * cenado algún dato. La operación Valor nos dirá el valor que tiene almacenado una posición del array. Para que pueda ser
 * tratado correctamente el problema, ha de tenerse en cuenta que hacen falta dos constructores del tipo entero que los llama-
 * remos Comienzo y Final de tal manera que el constructor Crear que crea el vector vacío, lo pueda hacer entre los rangos
 * determinados.
 *
 * Solución
 *
 * TAD Vector (VALORES: Elementos de un cierto tipo;
 *             OPERACIONES: Crear, Existe, Asignar y Valor)
 *
 * Sintaxis:
 *
 *   *Crear                             → Vector
 *   *Asignar(Vector, Entero, Elemento) → Vector
 *   Existe(Vector, Entero)             → Boolean
 *   Valor(Vector, Entero)              → Elemento
 *
 * Semántica: Para todo m, n de tipo entero; para todo e, e1, e2 elemento; para todo v de tipo
 *            vector.
 *
 *   / *Se supone que m, n son enteros dentro del rango comienzo, final. La primera especificación es
 *   una ecuación que indica la semántica del constructor Asignar* /
 *
 *   Asignar(Asignar(v, m, e1), n, e)) ⇒ si m = n entonces
 *                                          Asignar(v, m, e)
 *                                       si_no
 *                                          Asignar(Asignar(v, n, e), m, e1))
 *                                       fin_si
 *   Existe(Crear, m)                  ⇒ False
 *   Existe(Asignar(v, m, e), n)       ⇒ or(m = n, Existe(v, n))
 *   Valor(Crear, m)                   ⇒ Error
 *   Valor(Asignar(v, m, e), n)        ⇒ si m = n entonces
 *                                          e
 *                                       si_no
 *                                          Valor(v, n)
 *                                       fin_si
 */

int main(void)
{
    return 0;
}
