/*
 * Problema 7.7 (resuelto) - Capítulo 7, "Problemas resueltos básicos"
 * Páginas 158-159
 *
 * Enunciado:
 *   Definir la sintaxis y la semántica del TAD Alumnos de Segundo, como
 *   conjunto de todos los alumnos de segundo curso, y defina las
 *   operaciones: Insertar: introduce un nuevo alumno. Borrrar: borra un
 *   alumno del conjunto. EncontrarTodos: encuentra todos los alumnos que
 *   tengan el mismo nombre que uno dado. ContarAlumnos: nos indicará el
 *   total de alumnos del curso.
 *
 * El libro no da código C para este problema: la solución es una especificación algebraica del TAD (sintaxis y semántica).
 * Se transcribe la solución del libro en el comentario de abajo y main
 * solo devuelve 0.
 *
 * OBSERVACIÓN: el enunciado define Borrar como "borra un alumno del
 *   conjunto", pero la sintaxis Borrar(Ads) no recibe alumno y la semántica
 *   borra el último insertado. Se transcribe tal cual.
 */

/*
 * SOLUCIÓN DEL LIBRO
 *
 * Análisis
 *
 * Los constructores serán AdsVacío e Insertar. Se suponen definidos los Tipos Abstractos de Datos: Natural, con la cons-
 * tante Cero y la función Sucesor, y Boolean, con las constantes True y False.
 *
 * Solución
 *
 * TAD Ads(VALORES: Alumnos;
 *         OPERACIONES: Insertar, Borrar, EncontrarTodos, ContarAlumnos, Esvacio, Adsvacio)
 *
 * Sintaxis:
 *   *Adsvacio                                → Ads
 *   Esvacio(Ads)                             → Boolean
 *   *Insertar(Ads, Alumno)                   → Ads
 *   Borrar(Ads)                              → Ads
 *   EncontrarTodos(Ads, Alumno)              → Ads
 *   ContarAlumnos(Ads)                       → Natural
 *
 * Semántica: Para todo e1, e2 de tipo Alumnos; para             todo C de tipo Ads
 *   Esvacio(Adsvacio)                ⇒ True
 *   Esvacio(Insertar(C, e1))         ⇒ False
 *
 *   Borrar(Adsvacio)                  ⇒ Error
 *   Borrar(Insertar(C, e1))           ⇒ C
 *     / * Borra el último elemento que entró en la clase* /
 *   EncontrarTodos(Adsvacio, e1)      ⇒ Adsvacio
 *   EncontrarTodos(Insertar(C,e1),e2) ⇒ si e1 = e2 entonces
 *                                           Insertar(EncontrarTodos(C, e2), e1)
 *                                        si_no
 *                                           EncontrarTodos(C, e2)
 *                                        fin_si
 *   ContarAlumnos(Adsvacio)           ⇒ Cero
 *   ContarAlumnos(Insertar(C, e1))    ⇒ Sucesor(ContarAlumnos(C))
 */

int main(void)
{
    return 0;
}
