// * Demostracion de caminos mas cortos: Dijkstra y Bellman-Ford.
// Dijkstra requiere pesos no negativos; Bellman-Ford tambien permite negativos.

#include <iostream>

#include "graph_library/graph_library.hpp"

using namespace graph_library;

// Imprime la distancia desde el inicio hasta cada vertice.
// Sirve tanto para el resultado de Dijkstra como para el de Bellman-Ford.
// Una distancia vacia indica que no se encontro una ruta.
template <typename Graph, typename Result>
void print_distances(const Graph& graph, const Result& result) {
    graph.for_each_vertex([&](VertexId id) {
        std::cout << "  " << graph.vertex_data(id) << ": ";
        if (result.distance[id].has_value()) {
            std::cout << *result.distance[id] << "\n";
        } else {
            std::cout << "no alcanzable\n";
        }
    });
}

// Imprime un camino (lista de IDs) usando los nombres de los vertices.
// path_to devuelve un arreglo vacio cuando el destino es inalcanzable.
template <typename Graph>
void print_route(const Graph& graph, const DynamicArray<VertexId>& path) {
    if (path.size() == 0) {
        std::cout << "  (no hay camino)\n";
        return;
    }
    std::cout << "  ";
    for (std::size_t i = 0; i < path.size(); ++i) {
        std::cout << graph.vertex_data(path[i]);
        if (i + 1 < path.size()) std::cout << " -> ";
    }
    std::cout << "\n";
}

int main() {
    // * 1. Dijkstra: tiempos de trayecto (en minutos) entre lugares
    std::cout << "=== 1. Dijkstra (pesos no negativos) ===\n";

    GraphConfig config;
    config.weighting = GraphWeighting::weighted;  // no dirigido y con pesos

    AdjacencyList<const char*, int> mapa(config);
    VertexId casa = mapa.add_vertex("Casa");
    VertexId parque = mapa.add_vertex("Parque");
    VertexId escuela = mapa.add_vertex("Escuela");
    VertexId tienda = mapa.add_vertex("Tienda");
    VertexId plaza = mapa.add_vertex("Plaza");
    VertexId isla = mapa.add_vertex("Isla");  // sin ninguna conexion

    mapa.add_edge(casa, escuela, 10);
    mapa.add_edge(casa, parque, 3);
    mapa.add_edge(parque, escuela, 4);
    mapa.add_edge(escuela, tienda, 2);
    mapa.add_edge(parque, tienda, 8);
    mapa.add_edge(tienda, plaza, 7);

    DijkstraResult<int> desde_casa = dijkstra(mapa, casa);

    std::cout << "Minutos desde Casa:\n";
    print_distances(mapa, desde_casa);

    // path_to reconstruye el camino completo
    std::cout << "Mejor camino a la Plaza:\n";
    print_route(mapa, path_to(desde_casa, plaza));

    std::cout << "Mejor camino a la Isla:\n";
    print_route(mapa, path_to(desde_casa, isla));

    // * 2. Pesos negativos Bellman-Ford
    std::cout << "\n=== 2. Pesos negativos ===\n";

    GraphConfig config_negativos;
    config_negativos.direction = GraphDirection::directed;
    config_negativos.weighting = GraphWeighting::weighted;
    config_negativos.weight_policy = WeightPolicy::signed_values;  // permite negativos

    AdjacencyList<const char*, int> cuentas(config_negativos);
    VertexId p = cuentas.add_vertex("P");
    VertexId q = cuentas.add_vertex("Q");
    VertexId r = cuentas.add_vertex("R");

    cuentas.add_edge(p, q, 4);
    cuentas.add_edge(p, r, 5);
    cuentas.add_edge(r, q, -3);  // pasar por R y luego a Q cuesta 5 - 3 = 2

    // Demostramos error de dijkstra en este caso
    try {
        dijkstra(cuentas, p);
    } catch (const GraphError& e) {
        std::cout << "Dijkstra: " << e.what() << "\n";
    }

    BellmanFordResult<int> bellman = bellman_ford(cuentas, p);
    std::cout << "Bellman-Ford desde P:\n";
    print_distances(cuentas, bellman);
    std::cout << "Camino a Q:\n";
    print_route(cuentas, path_to(bellman, q));

    // * 3. Caso de ciclo negativo (no existe un "camino mas corto")
    std::cout << "\n=== 3. Ciclo negativo ===\n";

    AdjacencyList<const char*, int> ciclo(config_negativos);
    VertexId x = ciclo.add_vertex("X");
    VertexId y = ciclo.add_vertex("Y");
    VertexId z = ciclo.add_vertex("Z");

    ciclo.add_edge(x, y, 1);
    ciclo.add_edge(y, z, -2);
    ciclo.add_edge(z, x, -1);  // X -> Y -> Z -> X suma -2: se puede abaratar dando vueltas

    try {
        bellman_ford(ciclo, x);
    } catch (const NegativeCycleError& e) {
        std::cout << "Bellman-Ford: " << e.what() << "\n";
    }

    // * 4. Con una matriz de adyacencia se obtiene lo mismo
    std::cout << "\n=== 4. Dijkstra con matriz de adyacencia ===\n";

    AdjacencyMatrix<const char*, int> mapa_matriz(config);
    VertexId c = mapa_matriz.add_vertex("Casa");
    VertexId pa = mapa_matriz.add_vertex("Parque");
    VertexId e = mapa_matriz.add_vertex("Escuela");
    mapa_matriz.add_edge(c, e, 10);
    mapa_matriz.add_edge(c, pa, 3);
    mapa_matriz.add_edge(pa, e, 4);

    DijkstraResult<int> resultado = dijkstra(mapa_matriz, c);
    std::cout << "Minutos desde Casa:\n";
    print_distances(mapa_matriz, resultado);

    return 0;
}
