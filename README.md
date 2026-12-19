# Estructuras de datos en C: problemas del libro (ICD2344)

<img src="cover.png" width="200" alt="Portada del libro Estructuras de datos en C (Schaum)">

Transcripción a C11 de los problemas resueltos y propuestos de:

> Joyanes Aguilar, L.; Fernández Azuela, M.; Sánchez García, L.; Zahonero Martínez, I. *Estructuras de datos en C*. Serie Schaum. McGraw-Hill/Interamericana de España, 1.ª edición, 2005. ISBN 84-481-4512-7.

Se omiten los capítulos 1 y 2. Los números de página son los del libro impreso.

## Contenido

| Carpeta | Capítulo | Resueltos | Propuestos | Categorías del libro |
|---|---|---:|---:|---|
| [cap03](cap03/) | 3. Arrays o arreglos (listas y tablas), estructuras y uniones en C | 11 | 13 | Resueltos 3.1-3.7 · Avanzados 3.8-3.11 |
| [cap04](cap04/) | 4. Recursividad | 15 | 12 | Básicos 4.1-4.2 · Avanzados 4.3-4.15 |
| [cap05](cap05/) | 5. Algoritmos de búsqueda y ordenación | 19 | 14 | Básicos 5.1-5.7 · Seguimiento 5.8-5.13 · Algoritmos avanzados 5.14-5.19 |
| [cap06](cap06/) | 6. Archivos y algoritmos de ordenación externa | 8 | 9 | Seguimiento 6.1-6.3 · Básicos 6.4-6.6 · Avanzados 6.7-6.8 |
| [cap07](cap07/) | 7. Tipos abstractos de datos y objetos | 13 | 11 | Básicos 7.1-7.7 · Avanzados 7.8-7.13 |
| [cap08](cap08/) | 8. Listas, listas enlazadas | 10 | 13 | Básicos 8.1-8.5 · Avanzados 8.6-8.10 |
| [cap09](cap09/) | 9. Modificaciones de listas enlazadas | 8 | 12 | Básicos 9.1-9.4 · Avanzados 9.5-9.8 |
| [cap10](cap10/) | 10. Pilas y sus aplicaciones | 8 | 11 | Básicos 10.1-10.3 · Avanzados 10.4-10.8 |
| [cap11](cap11/) | 11. Colas, colas de prioridad y montículos | 13 | 9 | Básicos 11.1-11.11 · Avanzados 11.12-11.13 |
| [cap12](cap12/) | 12. Tablas de dispersión y funciones hash | 3 | 8 | Básicos 12.1-12.2 · Avanzados 12.3 |
| [cap13](cap13/) | 13. Árboles, árboles binarios y árboles ordenados | 14 | 10 | Básicos 13.1-13.11 · Avanzados 13.12-13.14 |
| [cap14](cap14/) | 14. Árboles binarios equilibrados | 12 | 10 | Seguimiento 14.1-14.8 · Básicos 14.9-14.11 · Avanzados 14.12 |
| [cap15](cap15/) | 15. Árboles B | 13 | 12 | Seguimiento 15.1-15.4 · Básicos 15.5-15.11 · Avanzados 15.12-15.13 |
| [cap16](cap16/) | 16. Grafos I: representación y operaciones | 13 | 11 | Básicos 16.1-16.11 · Avanzados 16.12-16.13 |
| [cap17](cap17/) | 17. Grafos II: Algoritmos | 26 | 13 | Resueltos básicos 17.1-17.14 · Básicos 17.15-17.21 · Avanzados 17.22-17.26 |
| [examen](examen/) | Ejercicios de examen (final del libro) | 6 | – | Ejercicios 1.1-1.6 |
| | **Total** | **192** | **168** | |

El problema 15.2 no lleva número en el libro (es el borrado de la clave 47, entre el 15.1 y el 15.3); se le asignó ese número.

## Convención de nombres

- `capNN/problema_NN_MM_resuelto.c`: problema resuelto NN.MM (por ejemplo `cap08/problema_08_04_resuelto.c` es el 8.4).
- `capNN/problema_NN_MM_propuesto.c`: problema propuesto MM del capítulo NN (solo enunciado y `int main(void) { return 0; }`).
- `examen/ejercicio_1_MM_resuelto.c`: ejercicio de examen 1.MM.

Cada archivo empieza con un comentario con el número, la página y el enunciado. Si el enunciado se reescribió (por ejemplo, para transcribir una figura) se indica `(enunciado reescrito)`.

Cuando el libro no da código C (trazas, tablas, pseudocódigo o solución en la web), el archivo tiene la solución del libro en un comentario y un `main` vacío.

## Marcas en los comentarios

| Marca | Significado |
|---|---|
| `CAMBIO` | Cambio de portabilidad o estilo sin cambiar el algoritmo (`void main`, `conio.h`, `gets`, `fflush(stdin)`, `"rt"`, comprobar `scanf`, etc.). |
| `CORRECCIÓN` | El código del libro no compila, se cuelga o tiene un error evidente; se corrige y se explica. |
| `OBSERVACIÓN` | Error lógico o de texto del libro que se conserva (casos borde, tablas con erratas, etc.). |
| `AÑADIDO` | Código o datos que no están en el libro: `main` de prueba, constantes supuestas, funciones que el libro "deja como ejercicio". |
| `DEPENDENCIA` ... `FIN DEPENDENCIA` | Código mínimo de otro problema (o reconstruido) para que el archivo compile solo. |
| `RECONSTRUIDA` | Función que el libro remite a su página web; se escribió a partir del análisis o pseudocódigo del libro y se probó. |
| `TODO` | Algo que falta: código que está en la web del libro, figuras no transcritas o símbolos ilegibles. |

## Cómo compilar

Cada archivo compila solo:

```bash
gcc -std=c11 -Wall -Wextra -pedantic cap08/problema_08_04_resuelto.c -lm -o problema
./problema
```

Para compilar todo (todos los archivos compilan sin errores ni avisos con estas opciones):

```bash
for f in cap*/*.c examen/*.c; do gcc -std=c11 -Wall -Wextra -pedantic "$f" -lm -o /tmp/p || echo "FALLA $f"; done
```

Los programas que leen archivos de datos deben ejecutarse desde su carpeta (por ejemplo `cd cap17 && ./problema < red_17_7.txt`):

| Archivo | Problema |
|---|---|
| [cap04/laber3.dat](cap04/laber3.dat) | 4.15 (laberinto) |
| [cap06/farmacia.txt](cap06/farmacia.txt) | 6.7 |
| [cap09/datos.dat](cap09/datos.dat) | 9.6 |
| [cap10/numeros.dat](cap10/numeros.dat) | 10.4 (números grandes) |
| [cap14/arminimo.dat](cap14/arminimo.dat) | 14.11 (árbol de la figura de la página 339) |
| [cap17/red_17_7.txt](cap17/red_17_7.txt) | 17.21 (red del 17.7) |
| [cap17/arcos.dat](cap17/arcos.dat) | 17.22 (ciudades y metros de cable) |

Todos los archivos de datos son `AÑADIDO`: el libro los menciona pero no los da.

## Pendientes (TODO)

Código en la página web del libro (no impreso): [8.10](cap08/problema_08_10_resuelto.c), [10.8](cap10/problema_10_08_resuelto.c), [11.1](cap11/problema_11_01_resuelto.c), [11.7](cap11/problema_11_07_resuelto.c), [11.11](cap11/problema_11_11_resuelto.c), [11.12](cap11/problema_11_12_resuelto.c), [11.13](cap11/problema_11_13_resuelto.c), [12.3](cap12/problema_12_03_resuelto.c), [13.1](cap13/problema_13_01_resuelto.c), [13.10](cap13/problema_13_10_resuelto.c), [13.12](cap13/problema_13_12_resuelto.c), [14.7](cap14/problema_14_07_resuelto.c), [14.8](cap14/problema_14_08_resuelto.c), [14.12](cap14/problema_14_12_resuelto.c), [15.12](cap15/problema_15_12_resuelto.c), [16.10](cap16/problema_16_10_resuelto.c), [16.11](cap16/problema_16_11_resuelto.c), [17.18](cap17/problema_17_18_resuelto.c), [17.23](cap17/problema_17_23_resuelto.c), [17.24](cap17/problema_17_24_resuelto.c), [Examen 1.1](examen/ejercicio_1_01_resuelto.c), [Examen 1.2](examen/ejercicio_1_02_resuelto.c), [Examen 1.3](examen/ejercicio_1_03_resuelto.c), [Examen 1.4](examen/ejercicio_1_04_resuelto.c), [Examen 1.5](examen/ejercicio_1_05_resuelto.c), [Examen 1.6](examen/ejercicio_1_06_resuelto.c). En 11.12, 14.12 y 15.12 las funciones que faltan se reconstruyeron (`RECONSTRUIDA`) y se probaron.

Figuras no transcritas (se transcribe el texto o las tablas): [5.13](cap05/problema_05_13_resuelto.c), [14.1](cap14/problema_14_01_resuelto.c), [14.3](cap14/problema_14_03_resuelto.c); también 12.3, 17.24 y los ejercicios de examen 1.2, 1.4, 1.5 y 1.6.

Símbolos ilegibles o datos que el libro no imprime (propuestos): [4.5 prop.](cap04/problema_04_05_propuesto.c), [4.7 prop.](cap04/problema_04_07_propuesto.c), [17.13 prop.](cap17/problema_17_13_propuesto.c).

## Enunciados reescritos

Solo para transcribir figuras (árboles o grafos) a texto, sin cambiar datos: [13.4](cap13/problema_13_04_resuelto.c), [14.6](cap14/problema_14_06_resuelto.c), [15.1](cap15/problema_15_01_resuelto.c), [15.2](cap15/problema_15_02_resuelto.c), [17.1](cap17/problema_17_01_resuelto.c), [17.2](cap17/problema_17_02_resuelto.c), [17.3](cap17/problema_17_03_resuelto.c), [17.4](cap17/problema_17_04_resuelto.c), [17.5](cap17/problema_17_05_resuelto.c), [17.6](cap17/problema_17_06_resuelto.c), [17.7](cap17/problema_17_07_resuelto.c), [17.11](cap17/problema_17_11_resuelto.c), [17.13](cap17/problema_17_13_resuelto.c), [Examen 1.4](examen/ejercicio_1_04_resuelto.c).

## Contribuciones

¿Encontraste un error o tienes una solución mejor? ¡Se agradece!

1. Haz un fork del repositorio.
2. Crea una rama: `git checkout -b mejora/descripcion`.
3. Compila con `gcc -std=c11 -Wall -Wextra -pedantic` antes de hacer el commit.
4. Abre un Pull Request explicando el cambio y en qué página del libro está el problema.

También puedes abrir un *Issue* si solo quieres reportar algo.
