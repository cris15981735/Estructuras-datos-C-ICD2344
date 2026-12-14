/*
 * Problema 15.1 (resuelto) - Capítulo 15, "Problemas de seguimiento"
 * Páginas 352-353
 *
 * Enunciado (enunciado reescrito):
 *   Describir paso a paso el proceso de inserción de la clave 26 en el
 *   siguiente árbol B de orden 5.
 *   [Figura transcrita:]
 *   Raíz: [18 49 69 92]{[7 9 11 15] [24 32 35 47] [51 57] [75 76 78] [94 97]}
 *
 * El libro no da código C para este problema: la solución es una traza paso a paso con figuras de árboles B.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Enunciado reescrito: el árbol de la figura (página 352) se transcribe.
 *   Notación de árboles B usada en este archivo: [k1 k2 ...] es una página
 *   con sus claves; [claves]{hijo1 hijo2 ...} indica sus ramas de izquierda
 *   a derecha.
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
 * El primer paso será bajar buscando la clave desde la raíz hasta comprobar
 * que dicha clave no existe.
 * [Figura: la búsqueda baja desde la raíz a la hoja A = [24 32 35 47]]
 *
 * Efectivamente, la clave 26 no se encuentra en el árbol y deberá ser insertada.
 *
 * Como no cabe en la página, se crea una nueva página y se distribuye la
 * información entre ambas.
 * [Figura: la hoja quedaría con 24 26 32 35 47 (5 claves, máximo 4)]
 *
 * La clave con valor intermedio o clave a subir es 32 y la NuevaRamaDer queda
 * como se indica, tras trasladar las claves y ramas necesarias a la nueva página.
 * [Figura: hoja [24 26], ClaveASubir = 32, NuevaRamaDer = [35 47]]
 *
 * Como la clave a subir tampoco cabe en la página donde debe ser insertada, se
 * crea una nueva página y se distribuye la información entre ambas.
 * [Figura: la raíz quedaría con 18 32 49 69 92; Nueva Página = [69 92]]
 *
 * La clave con valor intermedio o clave a subir es 49 y la NuevaRamaDer queda
 * como se indica, tras terminar de trasladar todas las ramas necesarias a la
 * nueva página.
 * [Figura: Raíz = [18 32]{[7 9 11 15] [24 26] [35 47]},
 *  ClaveASubir = 49, NuevaRamaDer = [69 92]{[51 57] [75 76 78] [94 97]}]
 *
 * Las sucesivas divisiones se han propagado hasta la raíz. y se necesita crear
 * un nuevo nodo donde se colocan la antigua Raíz, la ClaveASubir y NuevaRamaDer.
 * El puntero a este nodo se convierte en la nueva Raíz.
 * [Figura, árbol final:]
 * Nueva raíz: [49]{
 *     [18 32]{[7 9 11 15] [24 26] [35 47]}
 *     [69 92]{[51 57] [75 76 78] [94 97]}
 * }
 */

int main(void)
{
    return 0;
}
