/*
 * Problema 15.13 (resuelto) - Capítulo 15, "Problemas avanzados"
 * Páginas 365-367
 *
 * Enunciado:
 *   Se define un árbol B de orden m de la siguiente forma:
 *   1) Todas las hojas están a un mismo nivel.
 *   2) Todos los nodos internos menos la raíz tienen a lo sumo m+1 hijos y
 *      como mínimo (m+1) div 2.
 *   3) El número de claves en cada nodo interno es uno menos que el de sus
 *      hijos, y estas claves dividen a las de los hijos a manera de un árbol
 *      de búsqueda.
 *   4) La raíz tiene como máximo m+1 hijos, pero puede llegar a tener hasta
 *      2 si no es una hoja y ninguna si el árbol consta de raíz solamente.
 *   Se pide:
 *   a) Estudiar asintóticamente el número n de claves que puede almacenar un
 *      árbol B de orden m y altura h.
 *   b) Calcular el número máximo y mínimo de claves que se puede almacenar
 *      en función de h y m.
 *   c) Suponga que m = 9 y que se quieren almacenar un millón de claves.
 *      ¿Qué altura tendrá como máximo y mínimo el árbol B? Utilice 2^20, que
 *      es aproximadamente igual a un millón de claves. Compárelo con la
 *      altura de un árbol binario de búsqueda de mínima altura.
 *   d) Haga una estimación de h para que el árbol B pueda almacenar 100
 *      millones de claves (más del doble del número de habitantes estimado
 *      que tiene España) para m = 9. Compárelo con la altura de un árbol
 *      binario de búsqueda
 *   e) Como ya sabe cada vez que se da una orden de lectura en memoria
 *      externa se leen 512 Bytes, ó 2*512 Bytes, ó 4*512 Bytes dependiendo
 *      del sistema operativo. Suponga que el Arbol B se almacena en memoria
 *      externa (como así ocurre en la práctica) y que cada vez que se accede
 *      a la memoria externa se lea un nodo del árbol. Estime m cuando las
 *      claves a almacenar son enteras (2 Bytes) y estime la altura mínima y
 *      máxima que tendrá el árbol B para almacenar 100 millones de claves en
 *      alguno do los casos expuestos (por ejemplo para la altura máxima use
 *      4*512 y para la altura mínima use 2*512).
 *
 * El libro no da código C para este problema: la solución es un desarrollo matemático en texto.
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * Las fórmulas con superíndices y fracciones se transcriben en texto: a^b es
 *   potencia, log_b es logaritmo en base b y log10 el decimal (el libro
 *   escribe "log").
 *
 * OBSERVACIÓN: en c) y d) el libro escribe 1.000.0000 y 100.000.0000 (un
 *   cero de más) dentro de log_5; se conserva.
 *
 * OBSERVACIÓN: en d) el libro calcula alturas entre 8 y 12, pero concluye
 *   "con sólo altura entre 8 y 9"; se conserva.
 *
 * OBSERVACIÓN: en e), con 2*512 bytes caben unas 2*512/4 = 256 claves por
 *   nodo, no 512; la altura sería log_256(100.000.000) ≈ 3,3 y no log_512
 *   como escribe el libro (el resultado redondeado sigue siendo del orden de
 *   3 a 4 accesos). Se conserva el texto del libro.
 *
 * AÑADIDO (comprobado con Python): log_5(10^6) ≈ 8,58; log_5(10^8) ≈ 11,45;
 *   20 + log_2(100) ≈ 26,6; log_512(10^8) ≈ 2,95.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Solución
 *
 * a) El número n de claves que pueden almacenarse en las distintas alturas en
 *    función de m y h para el caso de almacenamiento máximo es:
 *
 *    Altura 1     m
 *    Altura 2     m*(m+1)
 *    Altura 3     m*(m+1)^2
 *    ........     .......
 *    Altura h     m*(m+1)^(h-1)
 *
 *    Teniendo en cuenta que los resultados obtenidos forman parte de los términos
 *    de una progresión geométrica de razón m+1 y conociendo que la fórmula de la
 *    suma de los h primeros términos de una progresión geométrica es:
 *
 *            m(m + 1)^(h-1) (m + 1) - m
 *        s = --------------------------
 *                   m + 1 - 1
 *
 *    después de simplificar queda la siguiente igualdad: n = (m + 1)^h - 1 y se
 *    deduce que n es O((m+1)^h). Es decir, el número de claves crece
 *    asintóticamente de acuerdo con una función potencial cuya base es el orden
 *    del árbol B más una unidad, y cuyo exponente es la altura del árbol B,
 *    independientemente del número exacto de claves que se almacene en cada nodo.
 *
 * b) A partir de la igualdad obtenida previamente en el apartado a que relaciona
 *    n con m y con h se tiene que el número máximo y mínimo de claves vienen
 *    dados respectivamente por:
 *
 *        n = (m + 1)^h - 1
 *
 *                  m/2
 *        n = --------------- (((m + 1)/2)^h - 1) ≈ ((m + 1)/2)^h - 1
 *            (m + 1)/2 - 1
 *
 *    En la última igualdad se ha tenido en cuenta que m div 2 ≈ (m+1)div 2 -1.
 *
 * c) Para el caso que se nos plantea m = 9 (poner m = 9 es para que m+1 valga 10 y sea bastante sencillo poner las igualdades),
 * con lo que para almacenar un millón de claves basta con establecer la siguiente igualdad para el caso de cada altura.
 *
 * 1.000.000 =(9+1)^h - 1               y            1.000.000 = ((9+1) div 2)^h - 1
 *
 * Entonces la altura h será respectivamente para los casos mínimo y máximo de:
 *
 * h = log10(1.000.000)= 6                h = log_5(1.000.0000) = 6*1,430676 ≈ 9
 *
 * Si se compara con la altura dada por un árbol binario de búsqueda y considerando que un árbol de estas características
 * almacena un total de n = 2^h - 1 claves se obtiene que la altura h es aproximadamente igual a 20, ya que
 *
 * 2^20 = 2^(10*2) ≈ 1.000*1.000 =1.000.000.
 * Obsérvese la diferencia entre el número de accesos a nodos en el caso de un árbol B y un árbol binario; pasa de estar entre
 * 6 y 9 a 20, si bien ambas siguen siendo logarítmicas.
 *
 * d) Para este análisis, de nuevo m = 9, con lo que para almacenar un total de cien millones de claves basta con establecer
 * la siguiente igualdad para el caso de cada un de las alturas:
 *
 * 100.000.000 =(9+1)^h - 1                 y        100.000.000 = ((9+1) div 2)^h - 1 = 5^h - 1
 *
 * por consiguiente la altura h será, respectivamente, para los casos mínimo y máximo de:
 *
 * h = log10(100.000.000) = 8                   h = log_5(100.000.0000) = 8*1,430676 ≈ 12
 *
 * Si se compara con la altura dada por un árbol binario de búsqueda y teniendo en cuenta que un árbol de estas caracterís-
 * ticas almacena un total de n = 2^h - 1 claves se obtiene que la altura h es aproximadamente igual a:
 *
 * 20 + log_2(100) ≈ 27, ya que 100*2^20 = 100*2^(10*2) ≈ 100*1.000*1.000 =100.000.000
 *
 * Observe que con sólo altura entre 8 y 9 se puede almacenar más del doble de habitantes que tiene España.
 *
 * e) Considere el caso de 4*512 Bytes. Teniendo en cuenta que un entero ocupa 2 Bytes y que hay que almacenar 2 enteros
 * correspondientes a la clave y la dirección (se ignora que el número de direcciones en un nodo de un árbol B es una más
 * que de claves) y que se quiere que la altura sea mínima, entonces el número total de claves a almacenar será aproxima-
 * damente igual 4*512/4 que son 512 con lo que la altura mínima será log_512(100.000.000) ≈ 3.
 * Para el caso de 2*512 Bytes y teniendo en cuenta las consideraciones anteriores, la altura máxima vendrá dada por log_512
 * (100.000.000) ≈ 3.
 * Tenga en cuenta este último resultado, para observar la importancia que tiene el árbol B cuando realmente se implemen-
 * ta en un disco, ya que el número real de accesos a disco para la realización de una operación de búsqueda es sólo de tres.
 */

int main(void)
{
    return 0;
}
