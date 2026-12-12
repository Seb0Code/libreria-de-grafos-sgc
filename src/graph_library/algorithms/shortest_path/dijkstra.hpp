#pragma once

#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>

#include "graph_library/detail/checked_add.hpp"
#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/structures/min_priority_queue.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Resultado de Dijkstra (puede existir que no haya un camino o no exista un resultado)
    // Se usa optional para indicarlo
    template <Weight WeightType>
    struct DijkstraResult {
        DynamicArray<std::optional<WeightType>> distance; // suma de pesos del camino mas barato
        DynamicArray<std::optional<VertexId>> parent;     // vertice anterior en ese camino
    };

    // Caminos mas cortos desde un punto de partida 'start' en un grafo con pesos NO negativos
    // Si el grafo tiene alguna arista negativa se lanza InvalidWeightError
    // En un grafo no ponderado (peso 1) equivale a contar aristas.
    // Debe cumplir las condiciones de graphlike para que u grafo pueda usar dijkstra
    template <GraphLike G>
    DijkstraResult<typename G::weight_type> dijkstra(const G& graph, VertexId start) {
        using W = typename G::weight_type;

        // si el vertice inicial no existe
        if (!graph.contains_vertex(start)) {
            throw InvalidVertexError("dijkstra: el vertice inicial no existe");
        }

        // Se rechaza el grafo completo si tiene una arista negativa
        // Se usa constexpr ya que en tipos sin signo no puede haber pesos negativos
        if constexpr (std::is_signed_v<W>) {
            graph.for_each_vertex([&](VertexId id) {
                graph.for_each_neighbor(id, [](VertexId, const W& weight) {
                    if (weight < 0) {
                        throw InvalidWeightError("dijkstra: no admite aristas con peso negativo");
                    }
                });
            });
        }

        DijkstraResult<W> result;
        
        // Creamos los arreglos
        result.distance = DynamicArray<std::optional<W>>(graph.id_bound(), std::nullopt);
        result.parent = DynamicArray<std::optional<VertexId>>(graph.id_bound(), std::nullopt);

        // Cola de prioridad minima
        MinPriorityQueue<VertexId, W> queue;

        // distancia inicial siempre es 0
        result.distance[start] = W{0};
        queue.push(start, W{0});

        // Mientras que la cola no este vacia (de prioridad)
        while (!queue.empty()) {
            // Procesamos un dato
            auto entry = queue.pop(); 
            VertexId current = entry.value;
            W current_distance = entry.priority;

            // Se descartan las entradas obsoletas (ya se habia encontrado una ruta mejor asi que ya no sirve)
            if (current_distance > *result.distance[current]) continue;

            // Se intenta mejorar la distancia de cada vecino pasando por current
            graph.for_each_neighbor(current, [&](VertexId next, const W& weight) {
                W candidate = detail::checked_add(current_distance, weight);

                // Mejoramos/actualizamos el camino por el nuevo camino solamente 
                // si nunca se alcanzo este vertice o si el nuevo camino es mas barato
                if (!result.distance[next].has_value() || candidate < *result.distance[next]) {
                    result.distance[next] = candidate;
                    result.parent[next] = current;
                    queue.push(next, candidate); // No se modifica la entrada vieja solo se inserta otra con la distancia mejor
                }
            });
        }

        return result;
    }

    // Reconstruye el camino del inicio hasta target siguiendo los padres hacia atras
    template <Weight WeightType>
    DynamicArray<VertexId> path_to(const DijkstraResult<WeightType>& result, VertexId target) {
        // Si el vertice no existe
        if (target >= result.distance.size()) {
            throw InvalidVertexError("path_to: el vertice no existe");
        }

        // Definimos el arreglo
        DynamicArray<VertexId> path;

        // Si no existe o no se encontro una distancia hasta ese camino devolvemos un arreglo vacio
        if (!result.distance[target].has_value()) return path;

        // Se recorre desde target hasta el inicio  
        // Avanzando por su padre mientras que 'v' tenga un valor
        for (std::optional<VertexId> v = target; v.has_value(); v = result.parent[*v]) {
            path.push_back(*v);
        }

        /// Invertimos la lista para que quede desde incio a target
        for (std::size_t i = 0; i < path.size() / 2; ++i) {
            std::swap(path[i], path[path.size() - 1 - i]);
        }
        return path;
    }
}