# Estructuras de datos en C: problemas del libro (ICD2344)

<img src="cover.png" width="200" alt="Portada del libro Estructuras de datos en C (Schaum)">

Problemas resueltos y propuestos del libro *Estructuras de datos en C* (serie Schaum), pasados a C11. Cada problema es un archivo `.c` que compila solo, con el enunciado al principio.

> Joyanes Aguilar, L.; Fernández Azuela, M.; Sánchez García, L.; Zahonero Martínez, I. *Estructuras de datos en C*. Serie Schaum. McGraw-Hill/Interamericana de España, 1.ª edición, 2005. ISBN 84-481-4512-7.

Están los capítulos 3 a 17 y los ejercicios de examen; se omiten los capítulos 1 y 2. Los números de página son los del libro impreso.

¿Te sirvió? Deja una estrella con el botón **Star**, arriba en esta página: ayuda a que otros estudiantes lo encuentren.

## Cómo usarlo

1. Busca el problema en el índice de abajo. El archivo `cap08/problema_08_04_resuelto.c` es el problema 8.4 resuelto.
2. Compílalo y ejecútalo:

```bash
gcc -std=c11 -Wall -Wextra -pedantic cap08/problema_08_04_resuelto.c -lm -o problema
./problema
```

Si el programa lee un archivo de datos, ejecútalo desde su carpeta (por ejemplo `cd cap17 && ../problema`). Los archivos de datos están en la [lista de archivos de datos](#archivos-de-datos).

## Índice de capítulos

| Carpeta | Capítulo | Resueltos | Propuestos |
|---|---|---:|---:|
| [cap03](cap03/) | 3. Arrays o arreglos (listas y tablas), estructuras y uniones en C | 11 | 13 |
| [cap04](cap04/) | 4. Recursividad | 15 | 12 |
| [cap05](cap05/) | 5. Algoritmos de búsqueda y ordenación | 19 | 14 |
| [cap06](cap06/) | 6. Archivos y algoritmos de ordenación externa | 8 | 9 |
| [cap07](cap07/) | 7. Tipos abstractos de datos y objetos | 13 | 11 |
| [cap08](cap08/) | 8. Listas, listas enlazadas | 10 | 13 |
| [cap09](cap09/) | 9. Modificaciones de listas enlazadas | 8 | 12 |
| [cap10](cap10/) | 10. Pilas y sus aplicaciones | 8 | 11 |
| [cap11](cap11/) | 11. Colas, colas de prioridad y montículos | 13 | 9 |
| [cap12](cap12/) | 12. Tablas de dispersión y funciones hash | 3 | 8 |
| [cap13](cap13/) | 13. Árboles, árboles binarios y árboles ordenados | 14 | 10 |
| [cap14](cap14/) | 14. Árboles binarios equilibrados | 12 | 10 |
| [cap15](cap15/) | 15. Árboles B | 13 | 12 |
| [cap16](cap16/) | 16. Grafos I: representación y operaciones | 13 | 11 |
| [cap17](cap17/) | 17. Grafos II: Algoritmos | 26 | 13 |
| [examen](examen/) | Ejercicios de examen (final del libro) | 6 | – |
| | **Total** | **192** | **168** |

## Cómo leer un archivo

- `problema_NN_MM_resuelto.c`: enunciado, solución del libro y un `main` que se puede ejecutar.
- `problema_NN_MM_propuesto.c`: solo el enunciado y `int main(void) { return 0; }`. Son para practicar.
- `examen/ejercicio_1_MM_resuelto.c`: ejercicio de examen 1.MM.

Cuando la solución del libro no es código (trazas, árboles o tablas), va en un comentario. Las figuras se pasaron a texto.

Los comentarios usan estas marcas:

| Marca | Qué significa |
|---|---|
| `CAMBIO` | Se cambió algo no portable (`void main`, `conio.h`, `gets`...) sin tocar el algoritmo. |
| `CORRECCIÓN` | El código del libro no compilaba o fallaba; se corrigió y se explica. |
| `OBSERVACIÓN` | Error del libro que se deja tal cual (casos borde, erratas en figuras o tablas). |
| `AÑADIDO` | No está en el libro: `main` de prueba, datos de prueba, supuestos. |
| `RECONSTRUIDA` | El libro remite el código a su página web, que no está disponible. Se escribió a partir del análisis del libro y se probó. |
| `DEPENDENCIA` | Código copiado de otro problema para que el archivo compile solo. |
| `TODO` | Dato que falta en el libro impreso. |

---

## Detalles técnicos

### Categorías del libro

El libro agrupa los problemas de cada capítulo en categorías; la numeración de los archivos es la del libro.

| Capítulo | Categorías |
|---|---|
| 3 | Resueltos 3.1-3.7 · Avanzados 3.8-3.11 |
| 4 | Básicos 4.1-4.2 · Avanzados 4.3-4.15 |
| 5 | Básicos 5.1-5.7 · Seguimiento 5.8-5.13 · Algoritmos avanzados 5.14-5.19 |
| 6 | Seguimiento 6.1-6.3 · Básicos 6.4-6.6 · Avanzados 6.7-6.8 |
| 7 | Básicos 7.1-7.7 · Avanzados 7.8-7.13 |
| 8 | Básicos 8.1-8.5 · Avanzados 8.6-8.10 |
| 9 | Básicos 9.1-9.4 · Avanzados 9.5-9.8 |
| 10 | Básicos 10.1-10.3 · Avanzados 10.4-10.8 |
| 11 | Básicos 11.1-11.11 · Avanzados 11.12-11.13 |
| 12 | Básicos 12.1-12.2 · Avanzados 12.3 |
| 13 | Básicos 13.1-13.11 · Avanzados 13.12-13.14 |
| 14 | Seguimiento 14.1-14.8 · Básicos 14.9-14.11 · Avanzados 14.12 |
| 15 | Seguimiento 15.1-15.4 · Básicos 15.5-15.11 · Avanzados 15.12-15.13 |
| 16 | Básicos 16.1-16.11 · Avanzados 16.12-16.13 |
| 17 | Resueltos básicos 17.1-17.14 · Básicos 17.15-17.21 · Avanzados 17.22-17.26 |
| Examen | Ejercicios 1.1-1.6 |

El problema 15.2 no lleva número en el libro (es el borrado de la clave 47, entre el 15.1 y el 15.3); se le asignó ese número.

### Compilar todo

Todos los archivos compilan sin errores ni avisos:

```bash
for f in cap*/*.c examen/*.c; do gcc -std=c11 -Wall -Wextra -pedantic "$f" -lm -o /tmp/p || echo "FALLA $f"; done
```

### Archivos de datos

El libro los menciona pero no los da: todos son `AÑADIDO`.

| Archivo | Problema |
|---|---|
| [cap04/laber3.dat](cap04/laber3.dat) | 4.15 (laberinto) |
| [cap06/farmacia.txt](cap06/farmacia.txt) | 6.7 |
| [cap09/datos.dat](cap09/datos.dat) | 9.6 |
| [cap10/numeros.dat](cap10/numeros.dat) | 10.4 (números grandes) |
| [cap11/DATOS.DAT](cap11/DATOS.DAT) | 11.13 (trabajos de la CPU) |
| [cap14/arminimo.dat](cap14/arminimo.dat) | 14.11 (árbol de la figura de la página 339) |
| [cap17/red_17_7.txt](cap17/red_17_7.txt) | 17.21 (red del 17.7) |
| [cap17/arcos.dat](cap17/arcos.dat) | 17.22 y 17.23 (ciudades y metros de cable) |
| [examen/Arch.txt](examen/Arch.txt) | Examen 1.6 (ejemplo de la página 440) |

El 12.3 crea sus propios archivos (`articulos.dat` e `indice.dat`) en la carpeta donde se ejecuta.

### Código reconstruido

El libro remite a su página web el código de estos problemas. Esa web no está disponible, así que el código se escribió a partir del análisis del libro (`RECONSTRUIDA`) y se probó:

[8.10](cap08/problema_08_10_resuelto.c), [11.1](cap11/problema_11_01_resuelto.c), [11.7](cap11/problema_11_07_resuelto.c), [11.11](cap11/problema_11_11_resuelto.c), [11.12](cap11/problema_11_12_resuelto.c), [11.13](cap11/problema_11_13_resuelto.c), [12.3](cap12/problema_12_03_resuelto.c), [13.12](cap13/problema_13_12_resuelto.c), [14.12](cap14/problema_14_12_resuelto.c), [15.12](cap15/problema_15_12_resuelto.c), [16.10](cap16/problema_16_10_resuelto.c), [16.11](cap16/problema_16_11_resuelto.c), [17.18](cap17/problema_17_18_resuelto.c), [17.23](cap17/problema_17_23_resuelto.c), [17.24](cap17/problema_17_24_resuelto.c), [Examen 1.1](examen/ejercicio_1_01_resuelto.c), [Examen 1.2](examen/ejercicio_1_02_resuelto.c), [Examen 1.3](examen/ejercicio_1_03_resuelto.c), [Examen 1.4](examen/ejercicio_1_04_resuelto.c), [Examen 1.5](examen/ejercicio_1_05_resuelto.c), [Examen 1.6](examen/ejercicio_1_06_resuelto.c).

Solo a partir del enunciado, porque el libro no da análisis: [10.8](cap10/problema_10_08_resuelto.c), [13.1](cap13/problema_13_01_resuelto.c), [13.10](cap13/problema_13_10_resuelto.c).

Los apartados c) y d) de [14.7](cap14/problema_14_07_resuelto.c) y [14.8](cap14/problema_14_08_resuelto.c) se calcularon con un programa AVL que se añadió a esos archivos; en a) y b) da los mismos árboles que el libro.

### Pendientes (TODO)

Quedan 3 propuestos con datos que el libro impreso no trae, así que no se pueden completar:

- [4.5 prop.](cap04/problema_04_05_propuesto.c) y [4.7 prop.](cap04/problema_04_07_propuesto.c): faltan símbolos en el texto (página 95).
- [17.13 prop.](cap17/problema_17_13_propuesto.c): la matriz A no está impresa (página 432).

### Enunciados reescritos

Solo para pasar figuras (árboles, grafos o planos) a texto, sin cambiar datos: [13.4](cap13/problema_13_04_resuelto.c), [14.1](cap14/problema_14_01_resuelto.c), [14.3](cap14/problema_14_03_resuelto.c), [14.6](cap14/problema_14_06_resuelto.c), [15.1](cap15/problema_15_01_resuelto.c), [15.2](cap15/problema_15_02_resuelto.c), [17.1](cap17/problema_17_01_resuelto.c), [17.2](cap17/problema_17_02_resuelto.c), [17.3](cap17/problema_17_03_resuelto.c), [17.4](cap17/problema_17_04_resuelto.c), [17.5](cap17/problema_17_05_resuelto.c), [17.6](cap17/problema_17_06_resuelto.c), [17.7](cap17/problema_17_07_resuelto.c), [17.11](cap17/problema_17_11_resuelto.c), [17.13](cap17/problema_17_13_resuelto.c), [17.24](cap17/problema_17_24_resuelto.c), [Examen 1.4](examen/ejercicio_1_04_resuelto.c).

## Contribuciones

¿Encontraste un error o tienes una solución mejor? ¡Se agradece!

1. Haz un fork del repositorio.
2. Crea una rama: `git checkout -b mejora/descripcion`.
3. Compila con `gcc -std=c11 -Wall -Wextra -pedantic` antes de hacer el commit.
4. Abre un Pull Request explicando el cambio y en qué página del libro está el problema.

También puedes abrir un *Issue* si solo quieres reportar algo.
