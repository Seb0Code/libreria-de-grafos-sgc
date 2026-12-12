#pragma once

#include <concepts>
#include <cstddef>

#include "graph_library/core/graph_types.hpp"

namespace graph_library
{
    // Esta es una lista de validaciones que un grafo debe pasar 
    // para que los algoritmos de los grafos funcionen correctamente
    // Esto es una ayuda para que al compilar el mismo compilador detecte errores en la implementacion
    // si los hay, y avise con un mensaje claro
    // Una plantilla con restricciones que utilizaran los algoritmos a la hora de recibir
    // cualquier tipo de grafo 
    template <typename G>
    concept GraphLike = requires(G g, const G cg, VertexId id,
                                 typename G::vertex_data_type data,
                                 typename G::weight_type weight)
    {
        // Tipos asociados (los algoritmos los deducen a partir del grafo)
        typename G::vertex_data_type;
        typename G::weight_type;

        // * Funciones de Consultas que debe tener el grafo (y el tipo de dato que deben devolver)
        { cg.vertex_count() } -> std::convertible_to<std::size_t>;
        { cg.edge_count() } -> std::convertible_to<std::size_t>;
        { cg.id_bound() } -> std::convertible_to<std::size_t>;
        { cg.is_directed() } -> std::convertible_to<bool>;
        { cg.contains_vertex(id) } -> std::convertible_to<bool>;
        { cg.has_edge(id, id) } -> std::convertible_to<bool>;
        { cg.vertex_data(id) } -> std::same_as<const typename G::vertex_data_type&>;

        // * Recorridos que debe poder hacer el grafo 
        cg.for_each_neighbor(id, [](VertexId, const typename G::weight_type&) {});
        cg.for_each_vertex([](VertexId) {});

        // * Funciones de Modificacion que debe cumplir el grafo 
        { g.add_vertex(data) } -> std::convertible_to<VertexId>;
        g.add_edge(id, id);
        g.add_edge(id, id, weight);
        g.remove_edge(id, id);
        g.remove_vertex(id);
    };
}