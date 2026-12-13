#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "graph_library/graph_library.hpp"

namespace
{
    using namespace graph_library;

    // Pide un numero y vuelve a preguntar si la entrada no es valida
    template <typename T>
    bool read_number(const std::string& prompt, T& value) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line)) return false;

            // Solo se acepta si toda la linea es un numero
            std::istringstream input(line);
            T parsed{};
            if (input >> parsed) {
                input >> std::ws;
                if (input.eof()) {
                    value = parsed;
                    return true;
                }
            }
            std::cout << "Entrada invalida. Intenta de nuevo.\n\n";
        }
    }

    // Pide un texto que no este vacio
    bool read_text(const std::string& prompt, std::string& value) {
        while (true) {
            std::cout << prompt;
            if (!std::getline(std::cin, value)) return false;
            if (!value.empty()) return true;
            std::cout << "El texto no puede estar vacio.\n\n";
        }
    }

    // Muestra cada vertice con sus vecinos
    template <typename Graph>
    void print_graph(const Graph& graph, bool weighted) {
        std::cout << "\nVertices: " << graph.vertex_count()
                  << " | Aristas: " << graph.edge_count()
                  << " | " << (graph.is_directed() ? "dirigido" : "no dirigido")
                  << "\n";

        graph.for_each_vertex([&](VertexId id) {
            std::cout << "  [" << id << "] " << graph.vertex_data(id) << " ->";
            graph.for_each_neighbor(id, [&](VertexId neighbor, const double& weight) {
                std::cout << " [" << neighbor << "] " << graph.vertex_data(neighbor);
                if (weighted) std::cout << " (" << weight << ")";
            });
            std::cout << "\n";
        });
    }

    // Muestra una lista de vertices en orden (recorridos y caminos)
    template <typename Graph>
    void print_order(const Graph& graph, const DynamicArray<VertexId>& order) {
        for (std::size_t i = 0; i < order.size(); ++i) {
            if (i > 0) std::cout << " -> ";
            std::cout << "[" << order[i] << "] " << graph.vertex_data(order[i]);
        }
        std::cout << "\n";
    }

    // Muestra la distancia y el camino hacia cada vertice
    template <typename Graph, typename Result>
    void print_shortest_paths(const Graph& graph, const Result& result) {
        graph.for_each_vertex([&](VertexId id) {
            std::cout << "  [" << id << "] " << graph.vertex_data(id) << ": ";
            if (!result.distance[id].has_value()) {
                std::cout << "inalcanzable\n";
                return;
            }

            std::cout << *result.distance[id] << " | camino: ";
            print_order(graph, path_to(result, id));
        });
    }

    // Menu principal: se repite hasta que el usuario elija salir
    template <typename Graph>
    void run_menu(Graph& graph, bool weighted) {
        bool running = true;
        while (running) {
            int choice = 0;
            std::cout << "\n=== Menu de prueba de grafos ===\n"
                      << "1. Agregar vertice\n"
                      << "2. Agregar arista\n"
                      << "3. Eliminar arista\n"
                      << "4. Eliminar vertice\n"
                      << "5. Mostrar grafo\n"
                      << "6. Consultar arista\n"
                      << "7. Recorridos BFS / DFS\n"
                      << "8. Caminos mas cortos\n"
                      << "9. Conectividad y ciclos\n"
                      << "0. Salir\n";
            if (!read_number("Opcion: ", choice)) return;

            try {
                switch (choice) {
                case 1: {
                    std::string label;
                    if (!read_text("Nombre/dato del vertice: ", label)) return;
                    const VertexId id = graph.add_vertex(label);
                    std::cout << "Vertice agregado con ID " << id << ".\n";
                    break;
                }
                case 2: {
                    VertexId from = 0;
                    VertexId to = 0;
                    if (!read_number("ID de origen: ", from) ||
                        !read_number("ID de destino: ", to)) return;
                    if (weighted) {
                        double weight = 0;
                        if (!read_number("Peso: ", weight)) return;
                        graph.add_edge(from, to, weight);
                    } else {
                        graph.add_edge(from, to);
                    }
                    std::cout << "Arista agregada.\n";
                    break;
                }
                case 3: {
                    VertexId from = 0;
                    VertexId to = 0;
                    if (!read_number("ID de origen: ", from) ||
                        !read_number("ID de destino: ", to)) return;
                    graph.remove_edge(from, to);
                    std::cout << "Arista eliminada.\n";
                    break;
                }
                case 4: {
                    VertexId id = 0;
                    if (!read_number("ID del vertice: ", id)) return;
                    graph.remove_vertex(id);
                    std::cout << "Vertice y sus aristas eliminados.\n";
                    break;
                }
                case 5:
                    print_graph(graph, weighted);
                    break;
                case 6: {
                    VertexId from = 0;
                    VertexId to = 0;
                    if (!read_number("ID de origen: ", from) ||
                        !read_number("ID de destino: ", to)) return;
                    std::cout << (graph.has_edge(from, to) ? "La arista existe.\n"
                                                         : "La arista no existe.\n");
                    break;
                }
                case 7: {
                    int algorithm = 0;
                    VertexId start = 0;
                    std::cout << "1. BFS (anchura)  2. DFS (profundidad)\n";
                    if (!read_number("Recorrido: ", algorithm) ||
                        !read_number("ID inicial: ", start)) return;
                    if (algorithm == 1) {
                        const BfsResult result = bfs(graph, start);
                        std::cout << "Orden BFS: ";
                        print_order(graph, result.order);
                        std::cout << "Distancias en aristas:\n";
                        graph.for_each_vertex([&](VertexId id) {
                            std::cout << "  [" << id << "] " << graph.vertex_data(id) << ": ";
                            if (result.distance[id].has_value()) {
                                std::cout << *result.distance[id] << "\n";
                            } else {
                                std::cout << "inalcanzable\n";
                            }
                        });
                    } else if (algorithm == 2) {
                        std::cout << "Orden DFS: ";
                        print_order(graph, dfs(graph, start));
                    } else {
                        std::cout << "Seleccion de recorrido desconocida.\n";
                    }
                    break;
                }
                case 8: {
                    int algorithm = 0;
                    VertexId start = 0;
                    std::cout << "1. Dijkstra (pesos no negativos)\n"
                              << "2. Bellman-Ford (admite pesos negativos)\n";
                    if (!read_number("Algoritmo: ", algorithm) ||
                        !read_number("ID inicial: ", start)) return;
                    if (algorithm == 1) {
                        std::cout << "Distancias y caminos con Dijkstra:\n";
                        print_shortest_paths(graph, dijkstra(graph, start));
                    } else if (algorithm == 2) {
                        std::cout << "Distancias y caminos con Bellman-Ford:\n";
                        print_shortest_paths(graph, bellman_ford(graph, start));
                    } else {
                        std::cout << "Algoritmo desconocido.\n";
                    }
                    break;
                }
                case 9: {
                    const ConnectedComponentsResult result = connected_components(graph);
                    std::cout << "Componentes conexas: " << result.count;
                    if (graph.is_directed()) std::cout << " (debilmente conexas)";
                    std::cout << "\n";
                    graph.for_each_vertex([&](VertexId id) {
                        std::cout << "  [" << id << "] " << graph.vertex_data(id)
                                  << " -> componente " << *result.component[id] << "\n";
                    });
                    std::cout << "Tiene ciclos: " << (has_cycle(graph) ? "si" : "no") << "\n";
                    break;
                }
                case 0:
                    running = false;
                    break;
                default:
                    std::cout << "Opcion desconocida.\n";
                    break;
                }
            } catch (const GraphError& error) {
                std::cout << "Error del grafo: " << error.what() << "\n";
            } catch (const std::exception& error) {
                std::cout << "Error: " << error.what() << "\n";
            }
        }
    }

    // Pregunta la configuracion de un grafo vacio
    bool configure_graph(GraphConfig& config) {
        int choice = 0;
        while (true) {
            std::cout << "Tipo de grafo:\n1. No dirigido\n2. Dirigido\n";
            if (!read_number("Seleccion: ", choice)) return false;
            if (choice == 1 || choice == 2) break;
            std::cout << "Seleccion invalida.\n";
        }
        config.direction = choice == 1 ? GraphDirection::undirected : GraphDirection::directed;

        while (true) {
            std::cout << "Pesos:\n1. No ponderado\n2. Ponderado\n";
            if (!read_number("Seleccion: ", choice)) return false;
            if (choice == 1 || choice == 2) break;
            std::cout << "Seleccion invalida.\n";
        }
        config.weighting = choice == 1 ? GraphWeighting::unweighted : GraphWeighting::weighted;

        if (config.weighting == GraphWeighting::weighted) {
            while (true) {
                std::cout << "Politica de pesos:\n"
                          << "1. Positivos (mayores que cero)\n"
                          << "2. No negativos (cero o mayores)\n"
                          << "3. Con signo (incluye negativos)\n";
                if (!read_number("Seleccion: ", choice)) return false;
                if (choice >= 1 && choice <= 3) break;
                std::cout << "Seleccion invalida.\n";
            }
            config.weight_policy = choice == 1 ? WeightPolicy::positive
                                : choice == 2 ? WeightPolicy::non_negative
                                              : WeightPolicy::signed_values;
        }
        return true;
    }

    // Devuelve la siguiente linea con datos (salta las vacias y los comentarios)
    bool next_line(std::istream& file, std::string& line) {
        while (std::getline(file, line)) {
            // Quitamos el '\r' que dejan los archivos creados en Windows
            if (!line.empty() && line.back() == '\r') line.pop_back();

            // Buscamos el primer caracter que no sea un espacio
            const std::size_t first = line.find_first_not_of(" \t");
            if (first != std::string::npos && line[first] != '#') return true;
        }
        return false;
    }

    // Lee la primera linea del archivo: config <direccion> <pesos> <politica>
    bool load_config(std::istream& file, GraphConfig& config) {
        std::string line, key, direction, weighting, policy;
        if (!next_line(file, line)) return false;

        // Separamos la linea en sus 4 palabras
        std::istringstream input(line);
        if (!(input >> key >> direction >> weighting >> policy) || key != "config") return false;

        // Direccion del grafo
        if (direction == "dirigido") config.direction = GraphDirection::directed;
        else if (direction == "no_dirigido") config.direction = GraphDirection::undirected;
        else return false;

        // Tipo de pesos
        if (weighting == "ponderado") config.weighting = GraphWeighting::weighted;
        else if (weighting == "no_ponderado") config.weighting = GraphWeighting::unweighted;
        else return false;

        // Politica de pesos
        if (policy == "positivo") config.weight_policy = WeightPolicy::positive;
        else if (policy == "no_negativo") config.weight_policy = WeightPolicy::non_negative;
        else if (policy == "con_signo") config.weight_policy = WeightPolicy::signed_values;
        else return false;

        return true;
    }

    // Lee el resto del archivo: "vertice <nombre>" y "arista <origen> <destino> [peso]"
    // Si una arista es invalida la libreria lanza la excepcion y la captura el main
    template <typename Graph>
    bool load_data(std::istream& file, Graph& graph, bool weighted) {
        std::string line;
        while (next_line(file, line)) {
            std::istringstream input(line);
            std::string key;
            input >> key; // primera palabra: indica que se va a cargar

            if (key == "vertice") {
                std::string name;
                // El nombre es todo lo que queda de la linea
                if (!std::getline(input >> std::ws, name)) return false;
                (void)graph.add_vertex(name);
            } else if (key == "arista") {
                VertexId from = 0, to = 0;
                if (!(input >> from >> to)) return false;

                if (weighted) {
                    double weight = 0;
                    if (!(input >> weight)) return false;
                    graph.add_edge(from, to, weight);
                } else {
                    graph.add_edge(from, to);
                }
            } else {
                return false; // palabra desconocida
            }
        }
        return true;
    }

    // Crea el grafo, carga los datos (si hay archivo) y abre el menu
    template <typename Graph>
    bool start(const GraphConfig& config, std::ifstream& file) {
        const bool weighted = config.weighting == GraphWeighting::weighted;
        Graph graph(config);

        // Solo hay archivo abierto si se eligieron los datos de prueba
        if (file.is_open()) {
            if (!load_data(file, graph, weighted)) {
                std::cout << "El archivo de datos tiene una linea invalida.\n";
                return false;
            }
            print_graph(graph, weighted);
        }

        std::cout << "\nGrafo listo. Los IDs no se reutilizan al eliminar vertices.\n";
        run_menu(graph, weighted);
        return true;
    }
}

int main()
{
    using namespace graph_library;

    // Preguntamos con que datos se quiere iniciar
    int source = 0;
    while (true) {
        std::cout << "Datos iniciales:\n1. Mapa de ciudades\n2. Tareas de un proyecto\n3. Grafo vacio\n";
        if (!read_number("Seleccion: ", source)) return 0;
        if (source >= 1 && source <= 3) break;
        std::cout << "Seleccion invalida.\n";
    }

    GraphConfig config;
    std::ifstream file;

    if (source == 3) {
        // Grafo vacio: el usuario elige la configuracion
        if (!configure_graph(config)) return 0;
    } else {
        // Datos de prueba: la configuracion viene en el archivo
        const std::string name = source == 1 ? "mapa.txt" : "tareas.txt";
        file.open("bin/" + name); // si se ejecuta desde la raiz del proyecto
        if (!file) {
            file.clear();
            file.open(name);      // si se ejecuta dentro de bin
        }
        if (!file || !load_config(file, config)) {
            std::cout << "No se pudo leer el archivo de datos.\n";
            return 1;
        }
    }

    // Preguntamos la representacion del grafo
    int representation = 0;
    while (true) {
        std::cout << "Representacion:\n1. Lista de adyacencia\n2. Matriz de adyacencia\n";
        if (!read_number("Seleccion: ", representation)) return 0;
        if (representation == 1 || representation == 2) break;
        std::cout << "Seleccion invalida.\n";
    }

    try {
        const bool started = representation == 1
            ? start<AdjacencyList<std::string, double>>(config, file)
            : start<AdjacencyMatrix<std::string, double>>(config, file);
        if (!started) return 1;
    } catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << "\n";
        return 1;
    }

    std::cout << "Programa finalizado.\n";
    return 0;
}