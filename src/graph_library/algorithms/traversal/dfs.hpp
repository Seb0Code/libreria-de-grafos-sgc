#pragma once

#include <cstddef>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/core/graph_interface_rules.hpp"
#include "graph_library/structures/stack.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Busqueda en profundidad con pila
    template <GraphLike G>
    DynamicArray<VertexId> dfs(const G& graph, VertexId start) {
        // Si el punto de partida no existe se lanza una excepcion
        if (!graph.contains_vertex(start)) {
            throw InvalidVertexError("dfs: el vertice inicial no existe");
        }

        // array donde se almacenaran los vertices encontrados ordenado en base a como se alcanzaron
        DynamicArray<VertexId> order;

        // ALmacena los visitados
        DynamicArray<bool> visited(graph.id_bound(), false);
        Stack<VertexId> stack;

        stack.push(start);

        // Mientras la pila no este vacia
        while (!stack.empty()) {
            // Procesamos el elemento tope de la pila
            VertexId current = stack.pop();

            // Si ya fue visitado se ignora y se salta a la siguiente iteracion
            if (visited[current]) continue;
            // sino se marca como visitado y se ingresa al arreglo de resultados
            visited[current] = true;
            order.push_back(current);

            // Se visita cada vecino y se apilan todos los vecinos que aun no se visitaron
            graph.for_each_neighbor(current, [&](VertexId next, const typename G::weight_type&) {
                if (!visited[next]) stack.push(next);
            });
        }

        // Devolvemos el resultado con los vertices
        return order;
    }
}