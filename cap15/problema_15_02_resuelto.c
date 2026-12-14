/*
 * Problema 15.2 (resuelto) - Capítulo 15, "Problemas de seguimiento"
 * Páginas 353-355
 *
 * Enunciado (enunciado reescrito):
 *   Describir paso a paso el proceso de borrado de la clave 47 en el
 *   siguiente árbol B de orden 5 obtenido en el problema anterior, 15.1
 *   [Figura transcrita:]
 *   Raíz: [49]{[18 32]{[7 9 11 15] [24 26] [35 47]}
 *              [69 92]{[51 57] [75 76 78] [94 97]}}
 *
 * El libro no da código C para este problema: la solución es una traza paso a paso con figuras de árboles B.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * NÚMERO SUPUESTO: en el libro este problema aparece sin número, entre el
 *   15.1 y el 15.3 (páginas 353-355); como no existe ningún 15.2 se le
 *   asigna ese número.
 *
 * Enunciado reescrito: el árbol de la figura se transcribe. Notación de
 *   árboles B usada en este archivo: [k1 k2 ...] es una página con sus
 *   claves; [claves]{hijo1 hijo2 ...} indica sus ramas de izquierda a
 *   derecha.
 *
 * Las figuras intermedias de la solución se resumen con la misma notación
 *   (marcadas [Figura]); las flechas y nombres de punteros de las figuras no
 *   se transcriben.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * En primer lugar se baja buscando en el árbol hasta que se encuentra la clave o
 * se determina que no está. En este caso la clave está en una hoja.
 * [Figura: A = [18 32], la clave está en A->Rama[2] = [35 47]]
 *
 * A continuación se quita la clave y se retrocede por el camino de búsqueda.
 * [Figura: A->Rama[2] = [35]]
 *
 * Como A->Rama[p] ha quedado con un número menor de claves que el mínimo
 * permitido, tiene hermano izquierdo y éste no posee suficientes claves como
 * para cederle una y quedarse con el mínimo aceptable, se efectúa la fusión o
 * combinación de ambos nodos
 * [Figura: Auxi izq = [24 26], P = 32, Auxi der = [35]]
 *
 * y se continúa retrocediendo por el camino de búsqueda.
 * [Figura: A = [49]{[18]{[7 9 11 15] [24 26 32 35]} [69 92]{...}}]
 *
 * Como A->Rama[0] ha quedado con un número menor de claves que el mínimo
 * permitido, sólo tiene hermano derecho, y éste no posee suficientes claves como
 * para cederle una y quedarse con el mínimo aceptable, se efectúa la fusión o
 * combinación entre A->Rama[0] y A->Rama[1].
 * [Figura: Auxi izq = [18 49 69 92]; se libera Auxi der]
 *
 * Como se ha bajado la última clave de la raíz del árbol, ésta debe ser
 * sustituida por Raiz->Rama[0].
 *
 * Por último, se libera el antiguo nodo raíz (Auxi) . Como puede observarse el
 * árbol ha decrecido en altura.
 * [Figura, árbol final:]
 * Raíz: [18 49 69 92]{[7 9 11 15] [24 26 32 35] [51 57] [75 76 78] [94 97]}
 */

int main(void)
{
    return 0;
}
