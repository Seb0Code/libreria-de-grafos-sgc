// * Demostracion de recorridos: BFS (en anchura) y DFS (en profundidad).
// Ambos empiezan en un vertice y solo visitan los vertices alcanzables desde el.

#include <iostream>
#include <optional>

#include "graph_library/graph_library.hpp"

using namespace graph_library;

// Imprime una lista de vertices usando el nombre guardado en cada uno
// El orden recibido depende del algoritmo y de la representacion del grafo
template <typename Graph>
void print_order(const Graph& graph, const DynamicArray<VertexId>& order) {
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::cout << graph.vertex_data(order[i]) << " ";
    }
    std::cout << "\n";
}

// Imprime el camino hasta 'target' siguiendo los padres que dejo el BFS
// El padre permite reconstruir la ruta sin guardar una copia del camino en BFS
template <typename Graph>
void print_bfs_path(const Graph& graph, const BfsResult& result, VertexId target) {
    // Si el vertice no se alcanzo, no tiene distancia
    if (!result.distance[target].has_value()) {
        std::cout << "  " << graph.vertex_data(target) << ": no es alcanzable\n";
        return;
    }

    // Se sube desde target hasta el inicio (el inicio no tiene padre)
    DynamicArray<VertexId> path;
    std::optional<VertexId> actual = target;
    while (actual.has_value()) {
        path.push_back(*actual);
        actual = result.parent[*actual];
    }

    std::cout << "  " << graph.vertex_data(target) << " (a " << *result.distance[target]
              << " aristas): ";
    // El camino quedo al reves, asi que se imprime de atras hacia adelante
    for (std::size_t i = path.size(); i > 0; --i) {
        std::cout << graph.vertex_data(path[i - 1]) << " ";
    }
    std::cout << "\n";
}

// Construye el mismo grafo en cualquier representacion para comparar resultados
template <typename Graph>
void build_graph(Graph& graph) {
    VertexId a = graph.add_vertex("A");
    VertexId b = graph.add_vertex("B");
    VertexId c = graph.add_vertex("C");
    VertexId d = graph.add_vertex("D");
    VertexId e = graph.add_vertex("E");
    VertexId f = graph.add_vertex("F");
    VertexId g = graph.add_vertex("G");

    // Un grupo conectado: A, B, C, D, E
    graph.add_edge(a, b);
    graph.add_edge(a, c);
    graph.add_edge(b, d);
    graph.add_edge(c, d);
    graph.add_edge(d, e);

    // Otro grupo aparte: F y G
    graph.add_edge(f, g);
}

int main() {
    // Dibujo del grafo:
    //
    //      A ---- B
    //      |      |        F ---- G
    //      C ---- D ---- E
    //
    AdjacencyList<const char*, int> lista;
    build_graph(lista);

    // * 1. BFS: visita por niveles, de lo mas cercano a lo mas lejano
    std::cout << "=== 1. BFS desde A ===\n";
    BfsResult bfs_result = bfs(lista, 0);  // 0 es el ID de A

    std::cout << "Orden de visita: ";
    print_order(lista, bfs_result.order);

    std::cout << "Caminos mas cortos (en aristas) desde A:\n";
    print_bfs_path(lista, bfs_result, 4);  // E
    print_bfs_path(lista, bfs_result, 3);  // D
    print_bfs_path(lista, bfs_result, 5);  // F: esta en otro grupo

    // *  2. DFS: se va por un camino hasta el fondo antes de volver
    std::cout << "\n=== 2. DFS desde A ===\n";
    DynamicArray<VertexId> dfs_order = dfs(lista, 0);

    std::cout << "Orden de visita: ";
    print_order(lista, dfs_order);
    std::cout << "(el orden depende de como se recorren los vecinos: es un DFS valido)\n";

    // * 3. Desde otro vertice
    std::cout << "\n=== 3. BFS desde F ===\n";
    BfsResult desde_f = bfs(lista, 5);
    std::cout << "Orden de visita: ";
    print_order(lista, desde_f.order);

    // * 4. Con una matriz de adyacencia el resultado es el mismo
    std::cout << "\n=== 4. Mismo grafo con matriz de adyacencia ===\n";
    AdjacencyMatrix<const char*, int> matriz;
    build_graph(matriz);

    BfsResult bfs_matriz = bfs(matriz, 0);
    std::cout << "BFS desde A: ";
    print_order(matriz, bfs_matriz.order);

    // * 5. Error: empezar desde un vertice que no existe
    std::cout << "\n=== 5. Error ===\n";
    try {
        bfs(lista, 99);
    } catch (const GraphError& e) {
        std::cout << "Error capturado: " << e.what() << "\n";
    }

    return 0;
}
