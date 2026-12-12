#pragma once

#include <cstddef>
#include <utility>
#include <new>

#include "graph_library/core/graph_errors.hpp"
#include "dynamic_array.hpp"

// Las estructuras pertenecen (tienen) a el mismo espacio de nombre
namespace graph_library
{
    // Cola de prioridad MINIMA con monticulo binario  
    template <typename T, typename Priority>
    class MinPriorityQueue {

        public:
            struct Entry {
                Priority priority;
                T value;
            };

        private:
            // Sube el elemento mientras sea menor que su padre
            void sift_up(std::size_t index)  {
                // Solo se calcula para los recien insertados (a excepcion del ubicado en la posicion 0)
                while (index > 0)  {
                    std::size_t parent = (index - 1) / 2;
                    // si la prioridad del indice actual es menor a la del padre no hacemos nada
                    if (!(heap_[index].priority < heap_[parent].priority)) break;
                    // si no intercambiamos valor e indice (para seguir buscando)
                    std::swap(heap_[index], heap_[parent]);
                    index = parent;
                }
            }

            // Baja el elemento mientras algun hijo sea menor
            void sift_down(std::size_t index) {
                const std::size_t count = heap_.size();
                while (true) {
                    // Ubicamos al hijo izquierdo
                    std::size_t left = 2 * index + 1;
                    // si no existe hacemos break
                    if (left >= count) break;

                    // ubicamos al izq como el mas pequeño
                    std::size_t smallest = left;

                    // Buscamos el derecho
                    std::size_t right = left + 1;

                    // si el derecho existe y es menor que el izquierdo
                    if (right < count && heap_[right].priority < heap_[left].priority) {
                        smallest = right; // ahora el derecho es el menor
                    }

                    // si ese elemento ya es menor que el indice actual salimos
                    if (!(heap_[smallest].priority < heap_[index].priority)) break;

                    // si no intercambiamos y repetimos
                    std::swap(heap_[index], heap_[smallest]);
                    index = smallest; // intercambio de indice para seguir buscando
                }
            }

            DynamicArray<Entry> heap_; // el monticulo

        public:

            // Ingresa el nuevo elemento y aplica sift up
            void push(T value, Priority priority) {
                heap_.push_back(Entry{priority, std::move(value)});
                sift_up(heap_.size() - 1);
            }

            // Consulta el de menor prioridad sin sacarlo
            const Entry& top() const {
                // Si el monticulo esta vacio lanzamos excepcion
                if (heap_.empty()) {
                    throw EmptyStructureError("top sobre una cola de prioridad vacia");
                }
                return heap_[0];
            }

            // Saca y devuelve el de menor prioridad
            Entry pop() {
                // Si el monticulo esta vacio lanzamos excepcion
                if (heap_.empty()) {
                    throw EmptyStructureError("pop sobre una cola de prioridad vacia");
                }

                // Guardamos el primero para devolverlo
                Entry result = std::move(heap_[0]);
                // Guardamos el ultimo
                Entry last = std::move(heap_.back());

                // Sacamos al ultimo (ya esta vacio)
                heap_.pop_back();

                // Si quedo vacio no hacemos nada
                // si no aplicamos un sift down para reorganizar el monticulo
                if (!heap_.empty()) {
                    heap_[0] = std::move(last); // movemos el ultimo como primero
                    sift_down(0); // reorganizamos con sift down
                }
                return result;
            }

            // Monticulo vacio
            bool empty() const { return heap_.empty(); }

            // Tamaño del monticulo
            std::size_t size() const { return heap_.size(); }

            // Limpiar
            void clear() { heap_.clear(); }
    };
}
