#pragma once

#include <cstddef>
#include <optional>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/detail/disjoint_set.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Resultado de las componentes conexas
    struct ConnectedComponentsResult {
        // Indice de la componente de cada vertice
        // Vacio (std::nullopt) si el ID no existe (fue eliminado)
        DynamicArray<std::optional<std::size_t>> component;
        // Cantidad de componentes/conjuntos
        std::size_t count = 0;
    };

    // Componentes conexas. Las componentes se numeran 0, 1, 2... segun el menor ID de cada una.
    // En un grafo DIRIGIDO se ignora el sentido de las aristas (componentes debiles):
    // dos vertices estan en la misma componente si hay un camino entre ellos
    // pudiendo recorrer las aristas en cualquier sentido.
    template <GraphLike G>
    ConnectedComponentsResult connected_components(const G& graph) {
        using W = typename G::weight_type;

        // Unimos todos los vertices conectados por aristas en conjuntos 
        DisjointSet sets(graph.id_bound());
        graph.for_each_vertex([&](VertexId from) {
            graph.for_each_neighbor(from, [&](VertexId to, const W&) {
                sets.unite(from, to);
            });
        });

        // Creamos un nuevo resulado e inicalizmaos los componentes todos vacios
        ConnectedComponentsResult result;
        result.component = DynamicArray<std::optional<std::size_t>>(graph.id_bound(), std::nullopt);

        // Creamos un nuevo arreglo para recolocar los valores que representan cad acomponente (comenzando desde 0)
        // Cada raiz recibe un numero de componente la primera vez que aparece
        DynamicArray<std::optional<std::size_t>> label_of_root(graph.id_bound(), std::nullopt);
        
        // Para cada vertice
        graph.for_each_vertex([&](VertexId id) {
            // Hallamos su padre
            const std::size_t root = sets.find(id);
            // Si aun no hemos asignado a esa raiz
            if (!label_of_root[root].has_value()) {
                // Le colocamos el valor del conteo actual y aumentamos el conteo
                label_of_root[root] = result.count;
                ++result.count;
            }
            // Copia su etiqueta de nodo jefe para cada vertice
            result.component[id] = label_of_root[root];
        });

        return result;
    }
}