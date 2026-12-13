// * Demostracion de conectividad (componentes conexas y deteccion de ciclos)
// Se muestran grafos dirigidos y no dirigidos, con ambas representaciones

#include <iostream>

#include "graph_library/graph_library.hpp"

using namespace graph_library;

// Imprime a que componente pertenece cada vertice.
// En grafos dirigidos la libreria calcula componentes debiles.
template <typename Graph>
void print_components(const Graph& graph) {
    ConnectedComponentsResult result = connected_components(graph);
    std::cout << "Componentes: " << result.count << "\n";
    graph.for_each_vertex([&](VertexId id) {
        std::cout << "  " << graph.vertex_data(id) << " -> componente " << *result.component[id]
                  << "\n";
    });
}

int main() {
    // * 1. Componentes conexas
    std::cout << "=== 1. Componentes conexas ===\n";

    // Tres grupos:
    //   - un triangulo: A-B, B-C y A-C
    //   - un camino: D-E y E-G
    //   - un vertice solo: F
    AdjacencyList<const char*, int> grafo;
    VertexId a = grafo.add_vertex("A");
    VertexId b = grafo.add_vertex("B");
    VertexId c = grafo.add_vertex("C");
    VertexId d = grafo.add_vertex("D");
    VertexId e = grafo.add_vertex("E");
    VertexId f = grafo.add_vertex("F");
    VertexId g = grafo.add_vertex("G");
    (void)f;  // F queda aislado: solo existe, no tiene aristas

    grafo.add_edge(a, b);
    grafo.add_edge(b, c);
    grafo.add_edge(a, c);
    grafo.add_edge(d, e);
    grafo.add_edge(e, g);

    print_components(grafo);

    // Si se elimina E, el camino D - E - G se parte en dos
    std::cout << "\nDespues de eliminar E:\n";
    grafo.remove_vertex(e);
    print_components(grafo);

    // * 2. Ciclos en un grafo no dirigido
    std::cout << "\n=== 2. Ciclos (no dirigido) ===\n";

    // El triangulo A - B - C es un ciclo
    std::cout << "El grafo tiene ciclo: " << has_cycle(grafo) << "\n";

    // Al eliminar B queda solo la arista A - C: ya no hay ciclo
    grafo.remove_vertex(b);
    std::cout << "Despues de eliminar B: " << has_cycle(grafo) << "\n";

    // Un bucle (una arista de un vertice consigo mismo) tambien es un ciclo
    grafo.add_edge(d, d);
    std::cout << "Despues de agregar un bucle en D: " << has_cycle(grafo) << "\n";

    // * 3. Ciclos en un grafo dirigido (tareas que dependen unas de otras)
    std::cout << "\n=== 3. Ciclos (dirigido) ===\n";

    GraphConfig config;
    config.direction = GraphDirection::directed;

    AdjacencyList<const char*, int> tareas(config);
    VertexId compilar = tareas.add_vertex("Compilar");
    VertexId probar = tareas.add_vertex("Probar");
    VertexId entregar = tareas.add_vertex("Entregar");

    tareas.add_edge(compilar, probar);   // Compilar antes que Probar
    tareas.add_edge(probar, entregar);   // Probar antes que Entregar

    std::cout << "Compilar -> Probar -> Entregar tiene ciclo: " << has_cycle(tareas) << "\n";

    // Si Entregar tuviera que ir antes que Compilar, las tareas se bloquean entre si
    tareas.add_edge(entregar, compilar);
    std::cout << "Despues de agregar Entregar -> Compilar: " << has_cycle(tareas) << "\n";

    // * 4. Con una matriz de adyacencia
    std::cout << "\n=== 4. Matriz de adyacencia ===\n";

    AdjacencyMatrix<const char*, int> matriz;
    VertexId m1 = matriz.add_vertex("M1");
    VertexId m2 = matriz.add_vertex("M2");
    VertexId m3 = matriz.add_vertex("M3");
    matriz.add_edge(m1, m2);  // M3 queda aislado

    print_components(matriz);
    std::cout << "Tiene ciclo: " << has_cycle(matriz) << "\n";
    (void)m3;

    return 0;
}
