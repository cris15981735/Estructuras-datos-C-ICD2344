/*
 * Problema 11.13 (resuelto) - Capítulo 11, "Problemas avanzados"
 * Páginas 267-268
 *
 * Enunciado:
 *   Se dispone de un sistema de computación que funciona de la siguiente
 *   forma: existen 2 niveles de prioridad (1,2). A cada nivel N la CPU le
 *   asigna un tiempo de 2 y 1 unidades de tiempo respectivamente. La CPU va
 *   eligiendo alternativamente trabajos de cada nivel, lógicamente siempre
 *   que existan trabajos. En cada nivel ocurre la siguiente situación. Si un
 *   trabajo no termina con el tiempo asignado, es el último trabajo de los
 *   que han llegado a ese nivel que se le vuelve a dar servicio. Se trata de
 *   realizar una emulación del sistema dando la orden de finalización de los
 *   trabajos para un conjunto de trabajos que se encuentran almacenados en
 *   un archivo de texto DATOS.DAT. Cada línea del archivo tiene la siguiente
 *   información: Nª_TRABAJO HORA_LLEGADA TIEMPO_CPU NIVEL Cada uno de los
 *   datos es entero. HORA_LLEGADA, son los segundos transcurridos desde que
 *   se encendió el sistema. TIEMPO_CPU, tiempo necesario para su computación
 *   en segundos. NIVEL, toma los valores 1,2. El archivo se encuentra
 *   ordenado de modo ascendente por el valor de HORA_LLEGADA. El archivo
 *   cabe en memoria central. No existen dos trabajos distintos que lleguen a
 *   la misma hora.
 *
 * RECONSTRUIDA: el libro remite el código a su página web (página 268),
 *   que no está disponible. El programa se escribió a partir de
 *   su análisis (transcrito abajo en SOLUCIÓN DEL LIBRO),
 *   con los nombres de funciones que da el libro, y se probó.
 * AÑADIDO: archivo DATOS.DAT de prueba (el libro no lo da); ejecutar desde
 *   la carpeta cap11. Supuestos no dichos en el libro: los niveles se
 *   alternan solo entre trabajos que ya han llegado y, si no hay ninguno, la
 *   CPU espera al siguiente.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Se usan como estructuras de datos fundamentales:
 *
 * • Dos colas de prioridad implementadas cada una de ellas con listas enlazadas ordenadas.
 * • Un array (arreglo) de tiempos que indica los tiempos de CPU de cada uno de los niveles de prioridad.
 *
 * La solución presentada se ha estructurado con las siguientes funciones:
 *
 * • InsertarNivel, coloca los datos de un registro en la cola de prioridad correspondiente. La prioridad viene dada por el
 *   campo HoraActual.
 * • SacarDeCola, extrae el primer dato de la cola de prioridad correspondiente.
 * • inicializar, lee el archivo e inserta los datos en las colas de prioridades.
 * • Cogertrabajo, toma el primer trabajo de la cola de prioridad correspondiente, actualiza el reloj del sistema, y dependiendo
 *   de que el tiempo que reste al trabajo sea mayor que el tiempo asignado de CPU inserta el trabajo en la cola de prioridad o
 *   no lo hace, por supuesto después de haber actualizado el campo TiempoResta y HoraActual en el primer caso.
 * • ElegirNivel, decide a qué nivel le corresponde tomar el trabajo, teniendo en cuenta todas las posibilidades.
 *
 * El programa principal inicializa los datos con el archivo, elige el nivel del que sale el primer trabajo, inicializa el reloj del
 * sistema y los tiempos de CPU asignado a cada uno de los niveles. Posteriormente realiza un bucle controlado por el fin de
 * datos en las colas de prioridad en el que llama a los módulos CogerTrabajo y ElegirNivel.
 *
 * Codificación (En página web del libro)
 */

#include <stdio.h>
#include <stdlib.h>

#define NIVELES 2

/* Datos de un trabajo. HoraActual es la prioridad en la cola: la hora de
   llegada al principio y, si vuelve a la cola, la hora a la que volvió. */
typedef struct
{
    int Numero;
    int HoraLlegada;
    int TiempoResta;           /* segundos de CPU que aún necesita */
    int Nivel;                 /* 1 o 2 */
    int HoraActual;
} Trabajo;

/* Cola de prioridad: lista enlazada ordenada por HoraActual creciente */
typedef struct NodoC
{
    Trabajo t;
    struct NodoC *sig;
} NodoC;

/* Inserta t en su cola. Con igual HoraActual va detrás de los que ya
   estaban: así un trabajo que no terminó pasa al último lugar. */
void InsertarNivel(NodoC **cola, Trabajo t)
{
    NodoC *nuevo = malloc(sizeof(NodoC));
    NodoC **p = cola;          /* enlace donde se engancha el nuevo nodo */
    if (nuevo == NULL)
    {
        puts("Sin memoria");
        exit(1);
    }
    nuevo->t = t;
    while (*p != NULL && (*p)->t.HoraActual <= t.HoraActual)
        p = &(*p)->sig;
    nuevo->sig = *p;
    *p = nuevo;
}

Trabajo SacarDeCola(NodoC **cola)   /* quita y devuelve el primero */
{
    NodoC *primero = *cola;
    Trabajo t = primero->t;
    *cola = primero->sig;
    free(primero);
    return t;
}

/* Lee el archivo (una línea por trabajo: número, hora de llegada, tiempo de
   CPU y nivel) y reparte los trabajos en las colas. */
void inicializar(const char *nombre, NodoC *colas[])
{
    FILE *f = fopen(nombre, "r");
    Trabajo t;
    int i;
    for (i = 0; i < NIVELES; i++)
        colas[i] = NULL;
    if (f == NULL)
    {
        printf("No se puede abrir %s\n", nombre);
        exit(1);
    }
    while (fscanf(f, "%d %d %d %d", &t.Numero, &t.HoraLlegada,
                  &t.TiempoResta, &t.Nivel) == 4)
    {
        if (t.Nivel < 1 || t.Nivel > NIVELES)
        {
            printf("Nivel no válido en el trabajo %d\n", t.Numero);
            exit(1);
        }
        t.HoraActual = t.HoraLlegada;
        InsertarNivel(&colas[t.Nivel - 1], t);
    }
    fclose(f);
}

/* Elige el nivel del siguiente trabajo. Se alterna con el último nivel
   servido (ultimo, índice 0 o 1), pero solo entre trabajos que ya han
   llegado (HoraActual <= *reloj). Si no ha llegado ninguno, el reloj
   avanza hasta la llegada más próxima. Devuelve -1 si no quedan trabajos. */
int ElegirNivel(NodoC *colas[], int ultimo, int *reloj)
{
    int pref = (ultimo + 1) % NIVELES;   /* nivel al que le toca */
    int otro = ultimo;
    if (colas[pref] == NULL && colas[otro] == NULL)
        return -1;
    if (colas[pref] != NULL && colas[pref]->t.HoraActual <= *reloj)
        return pref;
    if (colas[otro] != NULL && colas[otro]->t.HoraActual <= *reloj)
        return otro;
    /* la CPU espera al primer trabajo que llegue */
    if (colas[otro] == NULL ||
        (colas[pref] != NULL && colas[pref]->t.HoraActual <= colas[otro]->t.HoraActual))
    {
        *reloj = colas[pref]->t.HoraActual;
        return pref;
    }
    *reloj = colas[otro]->t.HoraActual;
    return otro;
}

/* Da servicio al primer trabajo del nivel: como mucho tiempos[nivel]
   segundos. Si no termina, vuelve a su cola con la hora actual. */
void CogerTrabajo(NodoC *colas[], int nivel, const int tiempos[], int *reloj)
{
    Trabajo t = SacarDeCola(&colas[nivel]);
    int usa = t.TiempoResta < tiempos[nivel] ? t.TiempoResta : tiempos[nivel];
    *reloj += usa;
    t.TiempoResta -= usa;
    if (t.TiempoResta > 0)
    {
        t.HoraActual = *reloj;
        InsertarNivel(&colas[nivel], t);
    }
    else
        printf("  trabajo %3d (nivel %d, llegó a %3d) termina en %4d\n",
               t.Numero, t.Nivel, t.HoraLlegada, *reloj);
}

int main(void)
{
    NodoC *colas[NIVELES];     /* colas[0] nivel 1, colas[1] nivel 2 */
    int tiempos[NIVELES] = {2, 1};   /* CPU asignada a cada nivel */
    int reloj = 0;             /* segundos desde que se encendió */
    int nivel, ultimo;
    inicializar("DATOS.DAT", colas);
    ultimo = NIVELES - 1;      /* así el primer turno es del nivel 1 */
    puts("Orden de finalización:");
    while ((nivel = ElegirNivel(colas, ultimo, &reloj)) != -1)
    {
        CogerTrabajo(colas, nivel, tiempos, &reloj);
        ultimo = nivel;
    }
    return 0;
}
