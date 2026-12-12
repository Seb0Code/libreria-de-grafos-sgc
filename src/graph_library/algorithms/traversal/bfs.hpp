#pragma once

#include <cstddef>
#include <optional>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/structures/queue.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Resultado de un BFS
    struct BfsResult {
        DynamicArray<VertexId> order; // vertices en orden de visita
        DynamicArray<std::optional<std::size_t>> distance; // distancia en aristas desde el inicio
        DynamicArray<std::optional<VertexId>> parent; // padre en el recorrido (el inicio no tiene padre)
    };

    // Busqueda en anchura 
    template <GraphLike G> // Usamos el contrato de graphlikei
    BfsResult bfs(const G& graph, VertexId start) {
        // Si el vertice inicial no existe
        if (!graph.contains_vertex(start)) {
            throw InvalidVertexError("bfs: el vertice inicial no existe");
        }

        // Aqui almacenamos el resultado del bfs
        BfsResult result;
        // Los arreglos se indexan por ID, por eso se dimensionan con id_bound()

        // Se crean los arays con valor incial de std::nullopt (significa que no almacenan nada)
        result.distance = DynamicArray<std::optional<std::size_t>>(graph.id_bound(), std::nullopt);
        result.parent = DynamicArray<std::optional<VertexId>>(graph.id_bound(), std::nullopt);

        Queue<VertexId> queue;

        // Un vertice esta visitado si ya tiene distancia (se marca al ENCOLAR, no al sacar)
        result.distance[start] = 0;
        queue.enqueue(start);

        // Mientras que la pila no este vacia
        while (!queue.empty()) {
            // Sacamos elementos de la pila
            VertexId current = queue.dequeue(); // Procesamos el vertice actual
            result.order.push_back(current); // Insertamos el elemento procesado en el array
            // que creamos

            // Para cada vecino que no se haya visitado calculamos padre y distancia
            graph.for_each_neighbor(current, [&](VertexId next, const typename G::weight_type&) {
                // si aun no se ha calculado su distancia (ende no se ha visitado)
                if (!result.distance[next].has_value()) {
                    // CAlculamos su padre y si distancia y lo volvemos aencolar para que sus vecinos
                    // sean revisado
                    result.distance[next] = *result.distance[current] + 1;
                    result.parent[next] = current;
                    queue.enqueue(next);
                }
            });
        }

        // Retornamos el resultado
        return result;
    }
}