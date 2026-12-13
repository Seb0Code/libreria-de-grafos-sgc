# Librería de Grafos

Librería de grafos reutilizable y con un solo encabezado (*header-only*), construida sobre estructuras de datos dinámicas propias.

> Proyecto de **Estructuras Dinámicas de Datos** · Autor: _Sebastián Gutiérrez_ · 12 de Diciembre de 2026

## Características

- **Dos representaciones** con la misma interfaz: lista de adyacencia (`AdjacencyList`) y matriz de adyacencia (`AdjacencyMatrix`).
- **Genérica:** el dato de cada vértice y el tipo del peso son parámetros de plantilla.
- **Configurable en tiempo de ejecución:** grafos dirigidos o no dirigidos, ponderados o no ponderados, con política de pesos (`GraphConfig`).
- **Identificadores de vértice estables:** al eliminar un vértice no se renumera ni se reutiliza ningún ID (se usa un borrado logico).
- **Algoritmos escritos una sola vez** contra un contrato (`GraphLike`), así que funcionan con cualquier representación:
  - recorridos: BFS y DFS;
  - caminos más cortos: Dijkstra y Bellman-Ford (con detección de ciclos negativos);
  - componentes conexas y detección de ciclos.
- **Manejo de errores** con excepciones propias.
- **Estructuras propias:** arreglo dinámico, lista enlazada, pila, cola y cola de prioridad mínima.

## Requisitos

- Un compilador con soporte de **C++20** (desarrollada con GCC en MinGW-w64, MSYS2 UCRT64).
- **CMake 3.20 o superior** para compilar el programa interactivo y las pruebas locales. La librería no necesita compilarse: basta con añadir la carpeta `src/` al *include path*.

## Estructura del proyecto

```text
graph_library/
├── CMakeLists.txt
├── README.md
├── bin/                    # ejecutable y datos de prueba (mapa.txt, tareas.txt)
└── src/
    ├── graph_library/      # la libreria (graph_library.hpp es el unico include)
    └── examples/           # ejemplos basicos y menu interactivo
```

## Compilar y ejecutar

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

El ejecutable principal es `bin/graph_interactive.exe` en Windows. Al iniciar permite cargar los datos de prueba de `bin/` o crear un grafo vacio, y escoger la representacion (lista o matriz), direccion, pesos y politica de pesos; luego mantiene un menu para crear, consultar y modificar el grafo, ejecutar BFS/DFS, Dijkstra/Bellman-Ford y revisar componentes y ciclos hasta que se seleccione salir.

Cada archivo de prueba presente produce su propio ejecutable en `build/`: `test_smoke`, `test_graph`, `test_dijkstra`, `test_algorithms`, `test_linked_list`, `test_representations` y `test_traversal`. Las pruebas son locales; si algun archivo no esta disponible, CMake lo informa y omite ese ejecutable. Se pueden ejecutar individualmente, por ejemplo `cmake --build build --target test_algorithms`, o en conjunto con CTest.

También se puede compilar un archivo suelto sin CMake:

```bash
g++ -std=c++20 -Wall -Wextra -I src src/examples/basic_graph.cpp -o basic_graph
```

### Usar la librería en otro proyecto

- **Sin CMake:** copia la carpeta `src/` y añade esa ruta al compilador (`-I src`).
- **Con CMake:** `add_subdirectory(graph_library)` y luego `target_link_libraries(mi_programa PRIVATE graph_library)`.

En ambos casos solo hace falta un include:

```cpp
#include "graph_library/graph_library.hpp"
```

## Inicio rápido

```cpp
#include <iostream>

#include "graph_library/graph_library.hpp"

using namespace graph_library;

int main() {
    // Grafo no dirigido con pesos (distancias en km)
    GraphConfig config;
    config.weighting = GraphWeighting::weighted;

    AdjacencyList<const char*, int> mapa(config);

    VertexId norte = mapa.add_vertex("Norte");
    VertexId centro = mapa.add_vertex("Centro");
    VertexId sur = mapa.add_vertex("Sur");

    mapa.add_edge(norte, centro, 120);
    mapa.add_edge(centro, sur, 80);

    // Distancias más cortas desde Norte
    DijkstraResult<int> resultado = dijkstra(mapa, norte);
    std::cout << "Distancia Norte -> Sur: " << *resultado.distance[sur] << " km\n";

    // Camino completo
    DynamicArray<VertexId> camino = path_to(resultado, sur);
    for (std::size_t i = 0; i < camino.size(); ++i) {
        std::cout << mapa.vertex_data(camino[i]) << " ";
    }
    std::cout << "\n";
    return 0;
}
```

Salida:

```text
Distancia Norte -> Sur: 200 km
Norte Centro Sur
```

La carpeta `src/examples/` contiene cuatro ejercicios basicos independientes y el programa interactivo principal:

| Ejemplo | Qué muestra |
|---|---|
| `basic_graph.cpp` | crear grafos (dirigido, no dirigido, ponderado), consultar, manejar errores, eliminar, usar la matriz |
| `traversal.cpp` | BFS, DFS y reconstrucción de caminos |
| `shortest_path.cpp` | Dijkstra, pesos negativos con Bellman-Ford y ciclos negativos |
| `connectivity.cpp` | componentes conexas y detección de ciclos |
| `interactive_graph.cpp` | menu interactivo persistente para probar ambas representaciones, configuraciones, operaciones y algoritmos |

El menu interactivo tambien puede compilarse sin CMake, como los ejercicios:

```bash
g++ -std=c++20 -Wall -Wextra -I src src/examples/interactive_graph.cpp -o bin/graph_interactive
```

### Formato de los datos de prueba

`bin/mapa.txt` y `bin/tareas.txt` usan una linea de configuracion seguida por vertices y aristas:

```text
config dirigido ponderado con_signo
vertice Analisis
vertice Diseno
arista 0 1 4
```

Se permiten lineas vacias y comentarios que comiencen con `#`. Las opciones de configuracion y los campos de cada arista se validan; ante un error, el programa indica la linea y no abre el menu con un grafo parcialmente cargado. Los IDs de los vertices se asignan segun el orden de las lineas `vertice`, asi que si se cambia ese orden tambien hay que revisar los IDs usados por todas las lineas `arista`.

## Guía de uso

### 1. Configurar el grafo

Todo grafo recibe un `GraphConfig` al crearse (si no se pasa ninguno, se usan los valores por defecto):

| Campo | Valores | Por defecto |
|---|---|---|
| `direction` | `GraphDirection::undirected`, `GraphDirection::directed` | `undirected` |
| `weighting` | `GraphWeighting::unweighted`, `GraphWeighting::weighted` | `unweighted` |
| `weight_policy` (solo grafos ponderados) | `WeightPolicy::positive`, `non_negative`, `signed_values` | `non_negative` |

Política de pesos: `positive` acepta pesos mayores que 0; `non_negative`, mayores o iguales a 0; `signed_values`, cualquier valor. **NaN e infinito siempre se rechazan.**

```cpp
GraphConfig config;
config.direction = GraphDirection::directed;
config.weighting = GraphWeighting::weighted;
config.weight_policy = WeightPolicy::signed_values;

AdjacencyMatrix<char, double> grafo(config);
```

### 2. Tipos

```cpp
AdjacencyList<VertexData, WeightType>
AdjacencyMatrix<VertexData, WeightType>
```

- `WeightType`: cualquier tipo aritmético que no sea `bool` (`int`, `long long`, `double`...).
- `VertexData`: cualquier tipo con **constructor por defecto** y asignación (`int`, `char`, `const char*`, estructuras propias...).
- **El peso siempre se guarda:** en un grafo no ponderado vale 1.

### 3. Operaciones

Las dos representaciones ofrecen exactamente las mismas operaciones:

| Método | Descripción | Puede lanzar |
|---|---|---|
| `add_vertex(dato)` | crea un vértice y devuelve su ID | `CapacityError` |
| `add_edge(a, b)` | crea una arista sin peso (se guarda con peso 1) | `InvalidVertexError`, `InvalidEdgeError` |
| `add_edge(a, b, peso)` | crea una arista con peso (solo grafos ponderados) | las anteriores y `InvalidWeightError` |
| `remove_edge(a, b)` | elimina una arista | `InvalidVertexError`, `InvalidEdgeError` si no existe |
| `remove_vertex(id)` | elimina el vértice y todas sus aristas, también las que le llegan | `InvalidVertexError` |
| `has_edge(a, b)` | indica si existe la arista de a a b | `InvalidVertexError` |
| `contains_vertex(id)` | indica si el vértice existe | nunca |
| `vertex_data(id)` | referencia al dato del vértice | `InvalidVertexError` |
| `vertex_count()`, `edge_count()` | cantidad de vértices y de aristas | nunca |
| `id_bound()` | siguiente ID que se entregaría (cota superior de los IDs) | nunca |
| `is_directed()` | indica si el grafo es dirigido | nunca |
| `for_each_vertex(f)` | llama a `f(VertexId)` por cada vértice existente | nunca |
| `for_each_neighbor(id, f)` | llama a `f(VertexId vecino, const peso&)` por cada vecino | `InvalidVertexError` |

Detalles:

- En un grafo **no dirigido**, `add_edge(a, b)` vale en los dos sentidos y `edge_count()` la cuenta **una sola vez**.
- Las aristas **duplicadas se rechazan** (en un grafo no dirigido, `(a, b)` y `(b, a)` son la misma arista).
- Los **bucles** `(a, a)` están permitidos y se guardan una sola vez.
- `add_vertex` está marcada `[[nodiscard]]`: hay que usar el ID que devuelve.

### 4. Identificadores de vértice

`add_vertex` devuelve un `VertexId` (un `std::size_t`) autoincremental. Los IDs son **estables**: al eliminar un vértice, los demás conservan su ID y el ID eliminado **no se reutiliza**. Por eso pueden quedar huecos, y los arreglos auxiliares indexados por ID deben dimensionarse con `id_bound()` y no con `vertex_count()`.

```cpp
VertexId a = grafo.add_vertex('A');   // 0
VertexId b = grafo.add_vertex('B');   // 1
grafo.remove_vertex(a);
VertexId c = grafo.add_vertex('C');   // 2 (no se reutiliza el 0)
```

### 5. Errores

La librería **lanza** excepciones y nunca imprime mensajes; el programa que la usa decide qué hacer. Todas heredan de `GraphError` (que hereda de `std::exception`) y deben capturarse por referencia constante:

```cpp
try {
    grafo.add_edge(a, 99);
} catch (const GraphError& e) {
    std::cout << e.what() << "\n";
}
```

| Excepción | Cuándo se lanza |
|---|---|
| `InvalidVertexError` | el vértice no existe o fue eliminado (también si el vértice inicial de un algoritmo no existe) |
| `InvalidEdgeError` | la arista ya existe (al crearla) o no existe (al eliminarla) |
| `InvalidWeightError` | peso explícito en un grafo no ponderado; peso que no cumple la política; Dijkstra con aristas negativas |
| `CapacityError` | se agotaron los IDs de vértice, se pidió un tamaño imposible o una suma de pesos desborda |
| `NegativeCycleError` | Bellman-Ford encontró un ciclo negativo alcanzable desde el inicio |
| `MemoryError` | no hay memoria disponible en las estructuras propias |
| `EmptyStructureError` | `pop`, `top`, `front`, `back`... sobre una estructura vacía |
| `OutOfRangeError` | índice fuera de rango en `DynamicArray::at` |

**"No hay camino" no es un error:** es un resultado (la distancia queda vacía).

### 6. Algoritmos

Todos reciben el grafo por referencia constante, funcionan con las dos representaciones y lanzan `InvalidVertexError` si el vértice inicial no existe.

| Algoritmo | Llamada | Resultado |
|---|---|---|
| BFS | `bfs(grafo, inicio)` | `BfsResult`: `order`, `distance`, `parent` |
| DFS | `dfs(grafo, inicio)` | `DynamicArray<VertexId>` con el orden de visita |
| Dijkstra | `dijkstra(grafo, inicio)` | `DijkstraResult<W>`: `distance`, `parent` |
| Bellman-Ford | `bellman_ford(grafo, inicio)` | `BellmanFordResult<W>`: `distance`, `parent` |
| Camino hasta un vértice | `path_to(resultado, destino)` | `DynamicArray<VertexId>` (vacío si no hay camino) |
| Componentes conexas | `connected_components(grafo)` | `ConnectedComponentsResult`: `component`, `count` |
| Ciclos | `has_cycle(grafo)` | `bool` |

Los arreglos `distance`, `parent` y `component` se **indexan por ID** y guardan `std::optional`: un valor vacío significa «no alcanzable» o «el ID no existe».

```cpp
BfsResult r = bfs(grafo, inicio);
if (r.distance[v].has_value()) {
    std::cout << "A " << *r.distance[v] << " aristas\n";
}
```

Notas de cada algoritmo:

- **BFS** devuelve, además del orden de visita, la distancia en aristas y el padre de cada vértice (el inicio no tiene padre).
- **DFS** es iterativo (con pila). El orden exacto depende de cómo se recorren los vecinos: la lista los entrega en orden de inserción y la matriz en orden creciente de ID.
- **Dijkstra** exige pesos no negativos: si el grafo tiene alguna arista negativa lanza `InvalidWeightError`. En un grafo no ponderado equivale a contar aristas.
- **Bellman-Ford** admite pesos negativos (con la política `signed_values`) y lanza `NegativeCycleError` si desde el inicio se alcanza un ciclo de peso total negativo. Un ciclo negativo que no se alcanza desde el inicio se ignora. En un grafo no dirigido, una sola arista negativa ya forma un ciclo negativo.
- **Componentes conexas:** se numeran 0, 1, 2... según el menor ID de cada una. En un grafo dirigido se ignora el sentido de las aristas (componentes débiles).
- **Ciclos:** en un grafo no dirigido un bucle cuenta como ciclo; en uno dirigido se usa el algoritmo de Kahn (ordenamiento topológico).

### 7. Estructuras propias

Las usa la librería internamente, pero también se pueden usar por separado incluyendo su archivo en `structures/`:

| Estructura | Uso en la librería | Operaciones principales |
|---|---|---|
| `DynamicArray<T>` | vértices, resultados de algoritmos | `push_back`, `pop_back`, `[]`, `at`, `back`, `reserve`, `size`, `capacity`, `clear` |
| `LinkedList<T>` | vecinos de cada vértice | `insert_front`, `insert_back`, `find_if`, `remove_first_if`, `remove_all_if`, `for_each` |
| `Stack<T>` | DFS | `push`, `pop`, `top`, `empty`, `size` |
| `Queue<T>` | BFS, detección de ciclos | `enqueue`, `dequeue`, `front`, `empty`, `size` |
| `MinPriorityQueue<T, P>` | Dijkstra | `push`, `pop`, `top`, `empty`, `size` |

`DynamicArray`, `LinkedList` y `MinPriorityQueue` se pueden copiar y mover; `Stack` y `Queue` **no se pueden copiar** (la copia está deshabilitada a propósito para evitar dobles liberaciones). Los accesos con `[]` en `DynamicArray` no verifican límites: para acceso comprobado se usa `at`.

## Limitaciones conocidas

- Si una suma de pesos no cabe en el tipo se lanza `CapacityError`; para pesos enormes usar un tipo mas amplio (`long long`).
- Los IDs eliminados no se reciclan, y el espacio de un vértice eliminado no se recupera (en la matriz permanecen su fila y su columna).
- La matriz usa memoria O(V²) aunque tenga pocas aristas.
- `VertexData` debe tener constructor por defecto.
- Las estructuras no son seguras para uso concurrente.

## Pruebas

Cada archivo de prueba se compila como ejecutable independiente y se puede ejecutar por separado o mediante `ctest`. Las pruebas comprueban resultados con macros propias y devuelven un codigo distinto de cero si algo falla.

| Prueba | Qué cubre |
|---|---|
| `test_smoke` | prueba de humo de la libreria y de las estructuras basicas |
| `test_graph` | creacion, consultas, direccion y eliminacion de aristas y vertices |
| `test_dijkstra` | distancias, reconstruccion de caminos, vertices inalcanzables y rechazo de pesos negativos |
| `test_linked_list` | copia, movimiento, asignacion y eliminaciones de la lista enlazada |
| `test_representations` | lista y matriz: IDs, aristas, errores, eliminacion, politicas de pesos y copia/movimiento |
| `test_traversal` | BFS, DFS y su comportamiento con vertices aislados, eliminados y grafos dirigidos |
| `test_algorithms` | Bellman-Ford, ciclos negativos, componentes conexas y deteccion de ciclos |

Las pruebas con instancias contadas (`Tracked`) comprueban que no quedan objetos vivos al terminar. Con `-DGRAPH_SANITIZE=ON` se habilitan AddressSanitizer y UBSan en compiladores compatibles.

## Convenciones del proyecto

- Namespace único: `graph_library`.
- Identificadores en inglés 
- Comentarios en español.
- Commits con el formato *Conventional Commits*: `tipo(ámbito): descripción`