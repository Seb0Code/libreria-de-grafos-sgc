#pragma once

#include <cstddef>
#include <utility>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/structures/linked_list.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Grafo con lista de adyacencia (cada vertice tiene su lista de vecinos)
    template <typename VertexData, Weight WeightType>
    class AdjacencyList {

        private:
            struct VertexSlot {
                VertexData data{};
                LinkedList<Edge<WeightType>> edges;
                bool active = false;
            };

            // Predicado
            // Contiene una funcion lambda que evalua si una arista va hacia 'target'
            static auto goes_to(VertexId target) {
                return [target](const Edge<WeightType>& edge) { return edge.destination == target; };
            }

            // Verifica si un vertice es valido
            void require_vertex(VertexId id) const {
                // Si no es valido se lanza una excepcion
                if (!contains_vertex(id)) {
                    throw InvalidVertexError("el vertice no existe o fue eliminado");
                }
            }

            // Logica comun de las dos add_edge. Orden de comprobaciones:
            // vertices, peso, duplicada. Solo despues se modifica el grafo.
            void insert_edge(VertexId src, VertexId dst, WeightType weight, bool explicit_weight) {
                // Se verifican que lso vertices existan
                require_vertex(src);
                require_vertex(dst);

                // Si el grafo es no ponderado y se exige un peso especifico se lanza la excepcion
                if (config_.weighting == GraphWeighting::unweighted) {
                    if (explicit_weight)
                    {
                        throw InvalidWeightError("un grafo no ponderado no acepta peso explicito");
                    }
                }
                // Si es ponderado // Evaluamos si es un peso valido para la plitica definida
                else if (!is_valid_weight(weight, config_.weight_policy)) {
                    // Si es invalido se lanza la excecpion
                    throw InvalidWeightError();
                }

                // Si ya existe esa arista
                if (has_edge(src, dst)) throw InvalidEdgeError("la arista ya existe");

                // Se crea la conexion
                slots_[src].edges.insert_back(Edge<WeightType>{dst, weight});

                // Si no es dirigido
                if (!is_directed() && src != dst) {
                    // Realizamos la conexion desde el otro vertice
                    try {
                        slots_[dst].edges.insert_back(Edge<WeightType>{src, weight});
                    }
                    catch (...) {
                        // Si falla la conexion opuesta se deshace la primera para que
                        // el grafo no queda a medias
                        slots_[src].edges.remove_first_if(goes_to(dst));
                        throw; // devolvemos la misma excepcion atrapada
                    }
                }

                ++edge_count_; 
            }

            DynamicArray<VertexSlot> slots_;
            GraphConfig config_;
            std::size_t vertex_count_ = 0;
            std::size_t edge_count_ = 0;

        public:
            // Los algoritmos se deducen a partir del grafo
            using vertex_data_type = VertexData;
            using weight_type = WeightType;

            explicit AdjacencyList(GraphConfig config = GraphConfig{}) : config_(config) {}

            // * Apartado de Consultas

            std::size_t vertex_count() const { return vertex_count_; }
            std::size_t edge_count() const { return edge_count_; }

            // Siguiente ID que se va a asignar
            std::size_t id_bound() const { return slots_.size(); }

            // Verifica la direccion del grafo
            bool is_directed() const { return config_.direction == GraphDirection::directed; }

            // Verifica si el id existe en el grafo
            bool contains_vertex(VertexId id) const {
                // Un ID existe si esta dentro del grafo y el vertice no fue eliminado
                return id < slots_.size() && slots_[id].active;
            }

            // Verifica si existe la arista de un vertice a otro
            // indicando el vertice de origen y el de destino (para no dirigidos es indiferente)
            bool has_edge(VertexId src, VertexId dst) const {
                // Si existen los vertices
                require_vertex(src);
                require_vertex(dst);

                return slots_[src].edges.find_if(goes_to(dst)) != nullptr;
            }

            // Devuelve una referencia al dato del id (modificable) siempte y cuando exista
            VertexData& vertex_data(VertexId id) {
                require_vertex(id);
                return slots_[id].data;
            }

            // Devuelve una refernecia no modificable
            const VertexData& vertex_data(VertexId id) const {
                require_vertex(id);
                return slots_[id].data;
            }

            // * Apartado de Recorridos

            // Aplica una funcion por cada vecino que teng aun vertice
            template <typename Function>
            void for_each_neighbor(VertexId id, Function function) const {
                // Verificamos que el vertice existe
                require_vertex(id);
                // usamos la funcion de la linked list que definimos y aplicamos la funcion
                slots_[id].edges.for_each(
                    [&function](const Edge<WeightType>& edge) { function(edge.destination, edge.weight); }
                );
            }

            // Aplica fuction para cada vertice siempre y cuando exista
            template <typename Function>
            void for_each_vertex(Function function) const {
                for (VertexId id = 0; id < slots_.size(); ++id) {
                    if (slots_[id].active) function(id);
                }
            }

            // * Apartado de Modificacion 

            // Crea un vertice y devuelve su ID
            // [[nodiscard]] se usa para que quien llma a la funcion no descarte su retorno
            [[nodiscard]] VertexId add_vertex(VertexData data = VertexData{}) {
                // Se comprueba que existan ids disponibles
                if (slots_.size() == max_vertex_id) {
                    throw CapacityError("AdjacencyList: se agotaron los IDs de vertice");
                }

                VertexSlot slot;
                slot.data = std::move(data);
                slot.active = true;
                slots_.push_back(std::move(slot));

                ++vertex_count_;
                return slots_.size() - 1;
            }

            // Crea una arista sin peso (se guarda con peso 1)
            void add_edge(VertexId src, VertexId dst) {
                insert_edge(src, dst, WeightType{1}, false);
            }

            // Arista con peso 
            void add_edge(VertexId src, VertexId dst, WeightType weight)  {
                insert_edge(src, dst, weight, true);
            }

            void remove_edge(VertexId src, VertexId dst) {
                // Verificar que esxistan los vertices 
                require_vertex(src);
                require_vertex(dst);

                // Si no se puede remover la arista lanzar excepcion
                if (!slots_[src].edges.remove_first_if(goes_to(dst))) {
                    throw InvalidEdgeError("remove_edge: la arista no existe");
                }

                // Si el grafo es no dirigido eliminamos la arista opuessta tambien
                // Ademas de que siempre y cuando no sea un bucle (para evitar ecxcepciones)
                if (!is_directed() && src != dst) {
                    slots_[dst].edges.remove_first_if(goes_to(src));
                }
                --edge_count_;
            }

            // Elimina el vertice y TODAS sus aristas, tambien las que le llegan
            void remove_vertex(VertexId id) {
                // si el vertice existe
                require_vertex(id);

                std::size_t removed = slots_[id].edges.size();

                // Buscamos en todos los vertices activos que apuntan al vertice a eliminar
                for (VertexId other = 0; other < slots_.size(); ++other) {
                    if (other == id || !slots_[other].active) continue;

                    std::size_t incoming = slots_[other].edges.remove_all_if(goes_to(id));
                    // En no dirigido esas entradas son el reflejo de las que ya contamos
                    if (is_directed()) removed += incoming;
                }

                slots_[id].edges.clear();
                slots_[id].data = VertexData{}; 
                slots_[id].active = false;

                edge_count_ -= removed; // Descontamos todas las aristas removidas
                --vertex_count_; 
            }
    };
}