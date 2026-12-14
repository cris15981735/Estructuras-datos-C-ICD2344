/*
 * Problema 11.12 (resuelto) - Capítulo 11, "Problemas avanzados"
 * Páginas 265-267
 *
 * Enunciado:
 *   El estacionamiento de coches (carros) de un aparcamiento se realiza en
 *   línea, con una capacidad máxima de hasta 12 coches. Los vehículos
 *   (carros) pueden incorporarse por la parte izquierda o por la derecha a
 *   la línea. La salida de un coche puede realizarse también por la parte
 *   izquierda o por la derecha de la línea. Si un coche llega a la línea y
 *   no hay capacidad para aparcar entonces se incorporara a una cola de
 *   espera para ser atendido. Esta cola de espera tiene una capacidad una
 *   capacidad máxima de 12 coches. Cuando un coche se sale de la línea, al
 *   quedar un aparcamiento libre permite que un coche de la cola de espera
 *   (si es que existe) sea eleminado de ella e incluido en la línea por el
 *   mismo sitio por el que salió el último coche.
 *   Escriba un programa interactivo para emular este aparcamiento teniendo
 *   en cuenta que I es Incorporación por la izquierda, D es Incorporación
 *   por la derecha, i salida por la izquierda, d salida por la derecha y x
 *   fin de la simulación.
 *
 * Análisis (libro): la línea es una bicola Bi y la espera una cola C, de
 * hasta 12 coches cada una. Un coche es su matrícula (cadena de hasta 51
 * caracteres). Se usan la bicola del 11.7 y la cola del 11.1 (ambas en
 * array circular) con TipoElemento Coche.
 *
 * TODO: el código de la cola (11.1) y de la bicola (11.7) está en la
 *   página web del libro, no en el libro impreso. Para que este archivo
 *   compile se reconstruyen a partir de lo que dicen sus análisis (págs.
 *   249-250 y 257-258): array circular de MAXIMO posiciones con una libre,
 *   de modo que caben MAXIMO - 1 = 12 coches. Ver DEPENDENCIA abajo.
 * Correcciones:
 *   - "matricula[51];" no tiene tipo (no compila): es char.
 * CAMBIO: "void main()" pasa a "int main(void)"; gets (eliminada en C11)
 *   pasa a fgets mediante leeLinea; si la entrada se acaba se termina (x).
 * OBSERVACIÓN: si la cola de espera también está llena, AnadeC solo avisa
 *   y el coche se pierde. Se conserva.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char matricula[51];        /* CORRECCIÓN: faltaba char */
} Coche;
typedef Coche TipoElemento;    /* Carro en Latinoamérica */

/* DEPENDENCIA (AÑADIDO, reconstruida; ver TODO): cola del 11.1 y bicola
   del 11.7 en array circular con 12 elementos como máximo */
#define MAXIMO 13              /* una posición queda siempre libre */

int sig(int i)                 /* siguiente posición en el círculo */
{
    return (i + 1) % MAXIMO;
}

int ant(int i)                 /* posición anterior en el círculo */
{
    return (i + MAXIMO - 1) % MAXIMO;
}

typedef struct
{
    int frente, final;         /* primer y último elemento */
    TipoElemento A[MAXIMO];
} Cola;

void VaciaC(Cola *C)
{
    C->frente = 0;
    C->final = MAXIMO - 1;
}

int EsvaciaC(Cola C)
{
    return sig(C.final) == C.frente;
}

int EstallenaC(Cola C)
{
    return sig(sig(C.final)) == C.frente;
}

void AnadeC(Cola *C, TipoElemento e)
{
    if (EstallenaC(*C))
    {
        puts("Cola llena");
        return;
    }
    C->final = sig(C->final);
    C->A[C->final] = e;
}

TipoElemento PrimeroC(Cola C)
{
    if (EsvaciaC(C))
    {
        puts("Cola vacía");
        exit(1);
    }
    return C.A[C.frente];
}

void BorraC(Cola *C)
{
    if (EsvaciaC(*C))
    {
        puts("Cola vacía");
        exit(1);
    }
    C->frente = sig(C->frente);
}

typedef Cola Bicola;           /* misma representación */

void VaciaBi(Bicola *B) { VaciaC(B); }
int EsvaciaBi(Bicola B) { return EsvaciaC(B); }
int EstallenaBi(Bicola B) { return EstallenaC(B); }
void AnadeBiF(Bicola *B, TipoElemento e) { AnadeC(B, e); }
TipoElemento PrimeroBiP(Bicola B) { return PrimeroC(B); }
void BorraBiP(Bicola *B) { BorraC(B); }

void AnadeBiP(Bicola *B, TipoElemento e)   /* entra por delante del frente */
{
    if (EstallenaBi(*B))
    {
        puts("Bicola llena");
        return;
    }
    B->frente = ant(B->frente);
    B->A[B->frente] = e;
}

TipoElemento PrimeroBiF(Bicola B)          /* el del final */
{
    if (EsvaciaBi(B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    return B.A[B.final];
}

void BorraBiF(Bicola *B)                   /* quita el del final */
{
    if (EsvaciaBi(*B))
    {
        puts("Bicola vacía");
        exit(1);
    }
    B->final = ant(B->final);
}
/* FIN DEPENDENCIA */

/* CAMBIO: lee una línea con fgets y quita el salto de línea (sustituye a gets) */
static void leeLinea(char *s, int tam)
{
    if (fgets(s, tam, stdin) != NULL)
        s[strcspn(s, "\n")] = '\0';
    else
        s[0] = '\0';
}

int main(void)   /* CAMBIO: el libro pone void main() */
{
    Coche coche;
    char ch;                   /* acción elegida */
    Bicola Bi;                 /* línea de aparcamiento */
    Cola C;                    /* cola de espera */
    int continuar = 1;
    VaciaBi(&Bi);
    VaciaC(&C);
    while (continuar)
    {
        puts("\n Entrada de datos: [acción: i/d/I/D] ");
        puts("\n i retirar izquierda d retirar derecha ");
        puts("\n I omsertar izquierda D insertar derecha ");
        puts(" Para terminar la simulación: x");
        do
        {
            if (scanf("%c%*c", &ch) != 1)   /* CAMBIO: fin de entrada = x */
                ch = 'x';
        } while (ch != 'i' && ch != 'd' && ch != 'I' && ch != 'D' && ch != 'x');
        if (ch == 'i')
        {
            if (!EsvaciaBi(Bi))
            {
                coche = PrimeroBiP(Bi);
                BorraBiP(&Bi);
                printf("Salida del coche: %s por la izquierda", coche.matricula);
                if (!EsvaciaC(C))
                {   /* si hay coches en cola de espera añadirlo */
                    coche = PrimeroC(C);
                    BorraC(&C);
                    AnadeBiP(&Bi, coche);
                }
            }
        }
        else if (ch == 'd')
        {
            if (!EsvaciaBi(Bi))
            {
                coche = PrimeroBiF(Bi);
                BorraBiF(&Bi);
                printf("Salida del coche: %s por la derecha", coche.matricula);
                if (!EsvaciaC(C))
                {   /* si hay coches en cola de espera añadirlo */
                    coche = PrimeroC(C);
                    BorraC(&C);
                    AnadeBiF(&Bi, coche);
                }
            }
        }
        else if (ch == 'I')
        {
            printf(" Introduzca matricula: ");
            leeLinea(coche.matricula, 51);   /* CAMBIO: gets */
            if (!EstallenaBi(Bi))
                AnadeBiP(&Bi, coche);
            else                           /* No cabe en la bicola ponerlo en cola de espera */
                AnadeC(&C, coche);
        }
        else if (ch == 'D')
        {
            printf(" Introduzca matricula: ");
            leeLinea(coche.matricula, 51);   /* CAMBIO: gets */
            if (!EstallenaBi(Bi))
                AnadeBiF(&Bi, coche);
            else                           /* No cabe en la bicola ponerlo en cola de espera */
                AnadeC(&C, coche);
        }
        continuar = !(ch == 'x');
    }
    return 0;
}
