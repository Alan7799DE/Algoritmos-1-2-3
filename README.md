# Clases y TDAs — Algoritmos 1, 2 y 3

Recopilación de las estructuras de datos y clases que implementé a mano durante las materias
de Algoritmos (1, 2 y 3) de la facultad. No incluye instalaciones de terceros, binarios,
archivos comprimidos ni material de la cátedra que no fue escrito por mí.

## algoritmos-1-y-2/ (TDAs en C y Python — Algoritmos 1 y 2)

### c/ — Estructuras de datos clásicas en C (struct + funciones, estilo TDA)

- **pila/** — Pila (stack) con arreglo dinámico: `pila.c/h`, pruebas del alumno y `main.c`.
- **cola/** — Cola (queue) enlazada: `cola.c/h`, pruebas y `main.c`.
- **lista_enlazada/** — Lista enlazada genérica con iterador interno/externo: `lista.c/h`.
- **abb/** — Árbol Binario de Búsqueda (inserción, borrado, recorridos in/pre/post-order),
  incluye `pila.c/h` y `lista.c/h` de soporte usados internamente.
- **heap/** — Heap (cola de prioridad) con arreglo dinámico y comparador genérico.
- **hash/** — Tabla de hash con redimensionamiento dinámico y manejo de colisiones por listas
  (incluye `lista.c/h` de soporte).
- **vector/** — Vector dinámico (array list) genérico.
- **tps/tp1/** — TP1: calculadora con notación infija/postfija (`dc.c`, `infix.c`) usando
  pila y cola propias.
- **tps/tp2_funciona/** — TP2 completo: procesamiento de un CSV grande combinando ABB, heap,
  hash, pila, cola y lista enlazada (versión que compila y funciona, preferida sobre la
  carpeta `tp2` original que tenía errores).

> Nota: se descartó la carpeta `abb_test` porque es el framework de pruebas que provee la
> cátedra (tiene LICENSE/README propios), no código propio del alumno.

### python/ — Clases y TDAs en Python

- **clases_punto_basico.py**, **clase_lista_enlazada_y_metodos.py**,
  **clases_punto_pilas_colas_listas.py**, **pilas_colas_y_metodos.py**, **vectores.py** —
  implementaciones de clases (`class Punto`, `class Pila`, `class Cola`, `class ListaEnlazada`,
  `class Vector`, etc.) hechas como ejercicios de clase.
- **clase_caja.py**, **clase_hotel.py** — ejemplos de clases con validación de invariantes
  (manejo de denominaciones de billetes, validación de atributos de un hotel).
- **grafos/** — TDA Grafo y algoritmos asociados (recorridos BFS/DFS, componentes fuertemente
  conexas, puntos de articulación, árbol de tendido mínimo, camino mínimo, orden topológico,
  backtracking). Tomado de `parcial3_grafos`, la versión más completa entre las tres carpetas
  duplicadas que usaban la misma clase `Grafo` (`grafo wikipedia`, `tp3_python`,
  `parcial3_grafos`).
- **tp3_laberinto/** — TP3: resolución de laberinto con pila y recursividad/backtracking
  (`pila.py`, `laberinto3.py`, `mapa2.py`, `ia_final.py`), tomando las versiones más recientes
  entre los varios intentos sueltos (`laberinto.py`, `laberinto2.py`, `ia.py`, `ia3.py`, etc.).

## algoritmos-3-oop/ (Clases en Smalltalk — Algoritmos 3, Pharo/Cuis)

Todos los `.st` contienen definiciones de clases reales (`subclass:`, `instanceVariableNames:`,
métodos y tests). Se ignoraron por completo las instalaciones de Apache Maven, OpenJDK y la VM
de Squeak que estaban mezcladas en la carpeta original — son herramientas de terceros, no código.

- **avispas-y-abejas/** — Modelado de ciclo reproductivo de avispas (jerarquía de clases con
  polimorfismo).
- **codigo-repetido/** — Ejercicio de refactor para eliminar código duplicado mediante herencia.
- **numeros/** — Jerarquía de clases numéricas resolviendo "if" con polimorfismo (dos partes).
- **stack/** — Implementación propia de una pila (Stack) en Smalltalk, con ejercicio extra.
- **parciales/** — Resoluciones de parciales de la cátedra Leveroni (Avispas y Abejas 2022,
  parcial 2020) y de la cátedra Suárez (`ParcialAlgoNui` + sus tests).
- **suarez-tps/** — TPs de la cátedra Suárez (TP0, TP0.5, TP1) con sus respectivas clases y tests.

Todo el contenido de `ALGO-TPS-RESUELTOS-NUESTROS` se priorizó como fuente principal por
incluir README propios por ejercicio; se complementó con `ALGO-TPS-RESUELTOS_POR_MI` para el
parcial 2020 y con los parciales sueltos en la raíz de la carpeta original.
