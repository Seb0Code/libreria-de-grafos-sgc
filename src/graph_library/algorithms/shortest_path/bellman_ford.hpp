#pragma once

#include <cstddef>
#include <optional>
#include <utility>

#include "graph_library/detail/checked_add.hpp"
#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Resultado de Bellman-Ford 
    template <Weight WeightType>
    struct BellmanFordResult {
        DynamicArray<std::optional<WeightType>> distance; // suma de pesos del camino mas barato
        DynamicArray<std::optional<VertexId>> parent;     // vertice anterior en ese camino
    };

    // Caminos mas cortos desde start (admite pesos negativos)
    // Si desde start se puede alcanzar un ciclo de peso total negativo se lanza NegativeCycleError
    template <GraphLike G>
    BellmanFordResult<typename G::weight_type> bellman_ford(const G& graph, VertexId start) {
        using W = typename G::weight_type;

        // El vertice inicial debe existir
        if (!graph.contains_vertex(start)) {
            throw InvalidVertexError("bellman_ford: el vertice inicial no existe");
        }

        BellmanFordResult<W> result;
        // Los arreglos se indexan por ID, por eso se dimensionan con id_bound()
        result.distance = DynamicArray<std::optional<W>>(graph.id_bound(), std::nullopt);
        result.parent = DynamicArray<std::optional<VertexId>>(graph.id_bound(), std::nullopt);
        result.distance[start] = W{0};

        // Revisa todas las aristas y baja el costo donde encuentre un camino mas barato
        // Devolviendo true si algo cambio
        auto improve_distances = [&]() {
            bool changed = false; // bandera que indica si se encontro al menos una mejora

            // Recorremos cada vertice
            graph.for_each_vertex([&](VertexId from) {
                // Si aun no existe un camino para llegar e un vertice terminamos
                if (!result.distance[from].has_value()) return; 

                // Para cada vecino del vertice
                graph.for_each_neighbor(from, [&](VertexId to, const W& weight) {
                    // Calculamos el nuevo costo
                    const W new_cost = detail::checked_add(*result.distance[from], weight);

                    // Si no habia ningun valor o si el nuevo costo es menor
                    if (!result.distance[to].has_value() || new_cost < *result.distance[to]) {
                        // Cambiamos la distancia
                        result.distance[to] = new_cost;
                        result.parent[to] = from;
                        changed = true; // activamos la bandera para reportar que hubo al menos un cambio
                    }
                });
            });

            return changed;
        };

        // Realizamos' V - 1 ' pasadas como maximo
        for (std::size_t pass = 1; pass < graph.vertex_count(); ++pass) {
            if (!improve_distances()) return result;
        }

        // Si aun s epuede mejorar significa que se encontro un ciclo de pesos negativo
        // Se lanaza NegativeCycleError
        if (improve_distances()) {
            throw NegativeCycleError("bellman_ford: hay un ciclo de peso negativo alcanzable desde el inicio");
        }
        return result;
    }

    // Reconstruye el camino del inicio hasta target siguiendo los padres hacia atras
    template <Weight WeightType>
    DynamicArray<VertexId> path_to(const BellmanFordResult<WeightType>& result, VertexId target) {
        // Si el vertice no existe
        if (target >= result.distance.size()) {
            throw InvalidVertexError("path_to: el vertice no existe");
        }

        // Arreglo donde se va a guardar el camino hasta target
        DynamicArray<VertexId> path;
        
        // Si la distancia hasta ese vertice no existe se retorna un arreglo vacio
        if (!result.distance[target].has_value()) return path;

        // Vamos avanzando a partir de sus padres desde target hasta llegar al inicio (no tiene padre)
        for (std::optional<VertexId> v = target; v.has_value(); v = result.parent[*v]) {
            path.push_back(*v);
        }

        // Invertimos para que quede ordenada y devolvemos
        for (std::size_t i = 0; i < path.size() / 2; ++i) {
            std::swap(path[i], path[path.size() - 1 - i]);
        }
        return path;
    }
}