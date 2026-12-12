#pragma once

#include <cstddef>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/detail/disjoint_set.hpp"
#include "graph_library/structures/dynamic_array.hpp"
#include "graph_library/structures/queue.hpp"

namespace graph_library
{
    namespace detail
    {
        // * No dirigido
        // Se recorre cada arista una vez y si se encuentra une dos vertices que ya estaban
        // conectados por otro camino, se encontro un ciclo hay un ciclo
        // Los lazos tambien se consideran ciclos
        template <GraphLike G>
        bool has_cycle_undirected(const G& graph) {
            using W = typename G::weight_type;

            DisjointSet sets(graph.id_bound());
            bool found = false; // bandera de control

            graph.for_each_vertex([&](VertexId from) {
                graph.for_each_neighbor(from, [&](VertexId to, const W&) {
                    // En no dirigido cada arista aparece dos veces (a->b y b->a): se mira una sola
                    if (found || to < from) return;
                    // si hay un lazo o los dos extremos ya estaban conectados
                    if (to == from || !sets.unite(from, to)) found = true; // encontramos un ciclo
                });
            });
            return found;
        }

        // Dirigido (algoritmo de Kahn), consiste en ir "retirando" los vertices sin aristas entrantes
        // Si despues de remover todo lo posible quedan vertices significa que forman un ciclo
        template <GraphLike G>
        bool has_cycle_directed(const G& graph) {
            using W = typename G::weight_type;

            // Cantidad de aristas entrantes de cada vertice  
            DynamicArray<std::size_t> incoming_counts(graph.id_bound(), 0);
            graph.for_each_vertex([&](VertexId from) {
                graph.for_each_neighbor(from, [&](VertexId to, const W&) {
                    ++incoming_counts[to];
                });
            });

            // Vertices libres
            Queue<VertexId> free_vertices;

            // Para cada vertice si no hay aristas entrantes se dice que es un vertice libre
            graph.for_each_vertex([&](VertexId id) {
                if (incoming_counts[id] == 0) free_vertices.enqueue(id);
            });

            std::size_t removed = 0;
            while (!free_vertices.empty()) {
                // Procesamos un vertice libre
                const VertexId current = free_vertices.dequeue();
                ++removed;
                // Al removerlo desaparecen sus aristas salientes 
                graph.for_each_neighbor(current, [&](VertexId next, const W&) {
                    // descontamos para cada vecino una arista entrante
                    --incoming_counts[next];
                    // si ese vecino se quedo sin aristas entrantes ahora es un vertice libre
                    if (incoming_counts[next] == 0) free_vertices.enqueue(next);
                });
            }

            // Si no se pudieron remover todos, los que quedan estan en un ciclo
            return removed < graph.vertex_count();
        }
    }

    // Indica si el grafo tiene algun ciclo
    template <GraphLike G>
    bool has_cycle(const G& graph) {
        if (graph.is_directed()) return detail::has_cycle_directed(graph);
        return detail::has_cycle_undirected(graph);
    }
}