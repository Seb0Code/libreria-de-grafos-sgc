#pragma once

#include <cstddef>
#include <utility>

#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/structures/dynamic_array.hpp"

namespace graph_library
{
    // Grafo con matriz de adyacencia (fila = origen, columna = destino)
    template <typename VertexData, Weight WeightType>
    class AdjacencyMatrix {

        private:
            // Estructura de una celda // Solo contiene un valor entre 1 o 0 y el peso
            struct Cell {
                bool present = false; // hay arista o no (1 o 0)
                WeightType weight{};  // peso (1 si el grafo no es ponderado)
            };

            DynamicArray<DynamicArray<Cell>> cells_; // matriz: cells_[fila][columna]
            DynamicArray<VertexData> data_;          // Almacena la data de los vertices
            DynamicArray<bool> active_;              // contiene si el vertice sigue activo
            GraphConfig config_;                     
            std::size_t vertex_count_ = 0;
            std::size_t edge_count_ = 0;

            // Verifica si un vertice existe
            void require_vertex(VertexId id) const {
                if (!contains_vertex(id)) {
                    throw InvalidVertexError("el vertice no existe o fue eliminado");
                }
            }

            // Misma logica y mismo orden de comprobaciones que en AdjacencyList
            void insert_edge(VertexId src, VertexId dst, WeightType weight, bool explicit_weight) {
                // Verificamos que existan los vertices
                require_vertex(src);
                require_vertex(dst);

                // Si no es ponderado y exige peso explicito enviamos una excepcion
                if (config_.weighting == GraphWeighting::unweighted) {
                    if (explicit_weight) {
                        throw InvalidWeightError("un grafo no ponderado no acepta peso explicito");
                    }
                }
                // Si el peso no es valido enviamos excepcion
                else if (!is_valid_weight(weight, config_.weight_policy)) {
                    throw InvalidWeightError();
                }

                // Si la celda ya esta ocupada
                if (cells_[src][dst].present) {
                    throw InvalidEdgeError("la arista ya existe");
                }

                // Ajustamos la celda
                cells_[src][dst] = Cell{true, weight};
                // Si no es dirigido y no es un bucle asignamos la celda opuesta
                if (!is_directed() && src != dst) {
                    cells_[dst][src] = Cell{true, weight};
                }
                ++edge_count_;
            }

        public:
            using vertex_data_type = VertexData;
            using weight_type = WeightType;

            explicit AdjacencyMatrix(GraphConfig config = GraphConfig{}) : config_(config) {}

            // * Apartado de Consultas

            std::size_t vertex_count() const { return vertex_count_; }
            std::size_t edge_count() const { return edge_count_; }

            // id siguiente a asignar
            std::size_t id_bound() const { return data_.size(); }

            bool is_directed() const { return config_.direction == GraphDirection::directed; }

            bool contains_vertex(VertexId id) const { return id < data_.size() && active_[id];}

            // Si una celda es 1, significa que exist euna arista
            bool has_edge(VertexId src, VertexId dst) const {
                // Verificamos si el vertice existe
                require_vertex(src);
                require_vertex(dst);
                return cells_[src][dst].present;
            }

            // Devuelve el dato por referencia
            VertexData& vertex_data(VertexId id) {
                require_vertex(id);
                return data_[id];
            }

            // Devuelve el dato por referencia constatnes
            const VertexData& vertex_data(VertexId id) const {
                require_vertex(id);
                return data_[id];
            }

            // * Apartado de Recorridos

            // Aplica una funcion a cada vecino 
            template <typename Function>
            void for_each_neighbor(VertexId id, Function function) const {
                require_vertex(id); // si el vertice existe
                for (VertexId other = 0; other < id_bound(); ++other) {
                    const Cell& cell = cells_[id][other];
                    // si el vertice esta activo y es su vecino aplicamos la funcion
                    if (active_[other] && cell.present) function(other, cell.weight);
                }
            }

            // Aplica una funcion para cada vertice
            template <typename Function>
            void for_each_vertex(Function function) const {
                for (VertexId id = 0; id < data_.size(); ++id) {
                    // si el id esta activo aplicamos la funcion
                    if (active_[id]) function(id);
                }
            }

            // * Apartado de Modificacion

            // Crea un vertice y devuelve su ID
            // Anade una columna nueva a cada fila existente y una fila nueva
            [[nodiscard]] VertexId add_vertex(VertexData data = VertexData{}) {
                const std::size_t old_side = id_bound();

                // se verifica que aun se puedan asignar ids
                if (old_side == max_vertex_id) {
                    throw CapacityError("AdjacencyMatrix: se agotaron los IDs de vertice");
                }

                // Primero se construye la nueva fila
                DynamicArray<Cell> new_row(old_side + 1, Cell{});

                // Se añade el dato
                data_.push_back(std::move(data));

                
                std::size_t extended = 0; 
                
                try {
                    // Activamos y añadimos el ultimo vertice añdido
                    active_.push_back(true);
                    // PAra cada fila vieja se añade una nueva columna
                    for (; extended < old_side; ++extended) {
                        cells_[extended].push_back(Cell{});
                    }
                    // AÑadimos la nuueva fila
                    cells_.push_back(std::move(new_row));
                }
                // Si ocurre un error
                catch (...) {
                    // Sacamos todas las filas que ingresamos
                    for (std::size_t row = 0; row < extended; ++row) {
                        cells_[row].pop_back();
                    }
                    // si se ingreso el nuevo id activo lo sacamos
                    if (active_.size() > old_side) active_.pop_back();
                    data_.pop_back(); // Sacamos la data tambien
                    throw; // devolvemos la misma excepcion atrapada
                }

                ++vertex_count_;
                return old_side; // el nuevo ID es la posicion que acaba de ocupar
            }

            // Arista sin peso
            void add_edge(VertexId src, VertexId dst) {
                insert_edge(src, dst, WeightType{1}, false);
            }

            // Arista con peso (grafos ponderados)
            void add_edge(VertexId src, VertexId dst, WeightType weight) {
                insert_edge(src, dst, weight, true);
            }

            void remove_edge(VertexId src, VertexId dst) {
                // Si los vertices existen
                require_vertex(src);
                require_vertex(dst);

                // Si la arista no existia lanzamos una excepcion
                if (!cells_[src][dst].present) {
                    throw InvalidEdgeError("remove_edge: la arista no existe");
                }
                // Si no eliminamos la celda (desconectar la arista)
                cells_[src][dst] = Cell{};
                
                // si es no dirigido se vacia tambien la celda opuesta
                // Se omiten los bucles porque ya fueron liberados
                if (!is_directed() && src != dst) {
                    cells_[dst][src] = Cell{};
                }
                --edge_count_;
            }

            // Elimina el vertice: vacia su fila y su columna y lo marca inactivo
            void remove_vertex(VertexId id) {
                // si el id existe
                require_vertex(id);
                std::size_t removed = 0; // Cantidad de aristas qeu vamos a remover

                // Contamos todos las aristas por la fila del id
                // eliminamos todas las aristas // se descativan
                for (std::size_t col = 0; col < id_bound(); ++col) {
                    if (cells_[id][col].present) {
                        cells_[id][col] = Cell{};
                        ++removed;
                    }
                }

                // Eliminamos las aristas entrantes (si es dirigido el grafo se cuentan dos veces)
                for (std::size_t row = 0; row < id_bound(); ++row) {
                    if (row != id && cells_[row][id].present) {
                        cells_[row][id] = Cell{};
                        if (is_directed()) ++removed;
                    }
                }

                data_[id] = VertexData{}; // libera recursos del dato
                active_[id] = false; // colocamos el vertice como inactivo

                // descontamos las aristas y los vertices de los contadores
                edge_count_ -= removed;
                --vertex_count_;
            }
    };
}