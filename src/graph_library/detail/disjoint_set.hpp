#pragma once

#include <cstddef>

#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Agrupa elementos unidos en conjuntos
    // Cada elemento apunta a un "padre" (El jefe de un conjunto se apunta a si mismo)
    // (Lo usan las componentes conexas y la deteccion de ciclos en grafos no dirigidos)
    class DisjointSet {

        private:
            DynamicArray<std::size_t> parent_; // arreglo qeu contiene lso jefes de cada grupo (los padres comunes de cada vertice)

        public:
            // Al inicio cada elemento es su propio conjunto
            explicit DisjointSet(std::size_t size) {
                parent_.reserve(size);
                for (std::size_t i = 0; i < size; ++i) {
                    parent_.push_back(i);
                }
            }

            // Devuelve el nodo jefe del subconjunto
            std::size_t find(std::size_t v) {
                // Mioentras que no sea jefe
                while (parent_[v] != v) {
                    // Avanzamos al proximo
                    v = parent_[v];
                }
                return v;
            }

            // Une los conjuntos de a y b
            // Devuelve false si ya estaban en el mismo conjunto y no hace nada
            bool unite(std::size_t a, std::size_t b) {
                const std::size_t root_a = find(a);
                const std::size_t root_b = find(b);
                if (root_a == root_b) return false; // ya estaban unidos
                // El padre de b ahora es a
                parent_[root_b] = root_a;
                return true;
            }
    };
}