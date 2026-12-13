// * Este ejercicio muestra las operaciones basicas de la libreria:
// crear vertices, conectar, consultar, manejar errores y eliminar elementos.

#include <iostream>

#include "graph_library/graph_library.hpp"

using namespace graph_library;

// Muestra cada vertice con sus vecinos (sin pesos)
// Graph puede ser una lista o una matriz: ambas tienen la misma interfaz.
template <typename Graph>
void print_graph(const Graph& graph) {
    graph.for_each_vertex([&](VertexId id) {
        std::cout << "  [" << id << "] " << graph.vertex_data(id) << " -> ";
        graph.for_each_neighbor(id, [&](VertexId neighbor, const int&) {
            std::cout << graph.vertex_data(neighbor) << " ";
        });
        std::cout << "\n";
    });
}

// Muestra cada vertice con sus vecinos y el peso de cada arista
template <typename Graph>
void print_weighted_graph(const Graph& graph) {
    graph.for_each_vertex([&](VertexId id) {
        std::cout << "  [" << id << "] " << graph.vertex_data(id) << " -> ";
        graph.for_each_neighbor(id, [&](VertexId neighbor, const int& weight) {
            std::cout << graph.vertex_data(neighbor) << "(" << weight << ") ";
        });
        std::cout << "\n";
    });
}

int main() {

    // * 1. Grafo no dirigido y no ponderado (red de amigos)
    std::cout << "=== 1. Red de amigos (no dirigido, sin pesos) ===\n";

    // Con la configuracion por defecto el grafo es no dirigido y no ponderado
    // Cada vertice guarda un dato (aqui un nombre) y las aristas guardan un peso entero
    AdjacencyList<const char*, int> amigos;

    // add_vertex devuelve el ID del vertice nuevo: se usa para crear las aristas
    VertexId ana = amigos.add_vertex("Ana");
    VertexId beto = amigos.add_vertex("Beto");
    VertexId carla = amigos.add_vertex("Carla");
    VertexId dani = amigos.add_vertex("Dani");
    VertexId eva = amigos.add_vertex("Eva");

    // Cada arista une IDs; los datos ("Ana", "Beto", etc.) solo son etiquetas
    amigos.add_edge(ana, beto);
    amigos.add_edge(ana, carla);
    amigos.add_edge(beto, carla);
    amigos.add_edge(carla, dani);

    std::cout << "Vertices: " << amigos.vertex_count() << "\n";
    std::cout << "Aristas: " << amigos.edge_count() << "\n";
    print_graph(amigos);

    // En un grafo no dirigido la arista vale en los dos sentidos
    std::cout << "Ana-Beto: " << amigos.has_edge(ana, beto) << "\n";
    std::cout << "Beto-Ana: " << amigos.has_edge(beto, ana) << "\n";
    std::cout << "Ana-Dani: " << amigos.has_edge(ana, dani) << "\n";
    std::cout << "Eva no tiene amigos (es un vertice aislado), id = " << eva << "\n\n";


    // * 2. Grafo dirigido (quien sigue a quien)
    std::cout << "=== 2. Seguidores (dirigido) ===\n";

    GraphConfig config_dirigido;
    config_dirigido.direction = GraphDirection::directed;

    AdjacencyList<const char*, int> seguidores(config_dirigido);
    VertexId luis = seguidores.add_vertex("Luis");
    VertexId maria = seguidores.add_vertex("Maria");
    VertexId pedro = seguidores.add_vertex("Pedro");

    seguidores.add_edge(luis, maria);   // Luis sigue a Maria
    seguidores.add_edge(maria, pedro);  // Maria sigue a Pedro

    print_graph(seguidores);
    std::cout << "Luis sigue a Maria: " << seguidores.has_edge(luis, maria) << "\n";
    std::cout << "Maria sigue a Luis: " << seguidores.has_edge(maria, luis) << "\n\n";

    // * 3. Grafo ponderado (distancias entre ciudades)
    std::cout << "=== 3. Carreteras (no dirigido, con pesos en km) ===\n";

    GraphConfig config_carreteras;
    config_carreteras.weighting = GraphWeighting::weighted;

    AdjacencyList<const char*, int> carreteras(config_carreteras);
    VertexId norte = carreteras.add_vertex("Norte");
    VertexId centro = carreteras.add_vertex("Centro");
    VertexId sur = carreteras.add_vertex("Sur");

    carreteras.add_edge(norte, centro, 120);
    carreteras.add_edge(centro, sur, 80);

    print_weighted_graph(carreteras);

    // * 4. Errores: la libreria lanza excepciones, el programa las captura
    std::cout << "\n=== 4. Manejo de errores ===\n";

    // Todos los errores heredan de GraphError, asi que basta capturar ese tipo
    try {
        amigos.add_edge(ana, 99);  // el vertice 99 no existe
    } catch (const GraphError& e) {
        std::cout << "Error 1: " << e.what() << "\n";
    }

    try {
        amigos.add_edge(ana, beto);  // esa arista ya existe
    } catch (const GraphError& e) {
        std::cout << "Error 2: " << e.what() << "\n";
    }

    try {
        amigos.add_edge(ana, dani, 5);  // el grafo no es ponderado: no admite peso
    } catch (const GraphError& e) {
        std::cout << "Error 3: " << e.what() << "\n";
    }

    try {
        carreteras.add_edge(norte, sur, -10);  // la politica por defecto no admite pesos negativos
    } catch (const GraphError& e) {
        std::cout << "Error 4: " << e.what() << "\n";
    }

    // Tambien se puede capturar un tipo de error concreto
    try {
        carreteras.vertex_data(50);
    } catch (const InvalidVertexError& e) {
        std::cout << "Error 5 (InvalidVertexError): " << e.what() << "\n";
    }

    // * 5. Eliminar aristas y vertices (los IDs no se reutilizan)
    std::cout << "\n=== 5. Eliminar ===\n";

    amigos.remove_edge(carla, dani);
    std::cout << "Despues de eliminar la arista Carla-Dani: " << amigos.edge_count() << " aristas\n";

    amigos.remove_vertex(beto);  // tambien borra sus aristas
    std::cout << "Despues de eliminar a Beto -> vertices: " << amigos.vertex_count()
              << ", aristas: " << amigos.edge_count() << "\n";
    std::cout << "Beto existe: " << amigos.contains_vertex(beto) << "\n";
    print_graph(amigos);

    // El ID de Beto (1) no se reutiliza: el vertice nuevo recibe el siguiente ID
    VertexId fer = amigos.add_vertex("Fer");
    std::cout << "ID de Fer: " << fer << " (el ID " << beto << " no se vuelve a usar)\n";
    std::cout << "Cota de IDs (id_bound): " << amigos.id_bound() << "\n\n";

    // * 6. La misma interfaz con una matriz de adyacencia
    std::cout << "=== 6. Matriz de adyacencia ===\n";

    // Se usa exactamente igual: solo cambia el nombre de la clase
    AdjacencyMatrix<const char*, int> matriz;
    VertexId a = matriz.add_vertex("A");
    VertexId b = matriz.add_vertex("B");
    VertexId c = matriz.add_vertex("C");
    matriz.add_edge(a, b);
    matriz.add_edge(b, c);

    print_graph(matriz);
    std::cout << "A-B: " << matriz.has_edge(a, b) << ", A-C: " << matriz.has_edge(a, c) << "\n";

    return 0;
}
