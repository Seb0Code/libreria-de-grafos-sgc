#pragma once

#include <cstddef>
#include <utility>
#include <new>

#include "graph_library/core/graph_errors.hpp"

// Las estructuras pertenecen (tienen) a el mismo espacio de nombre
namespace graph_library
{
    // Estructura cola
    template <typename T>
    class Queue {
        private:
            struct Node {
                T data;
                Node* next;

                explicit Node(T value) : data(std::move(value)), next(nullptr) {}
            };

            Node* first_;
            Node* last_;
            std::size_t size_;

        public:
            Queue() : first_(nullptr), last_(nullptr), size_(0) {}

            // Se prohibe la copia para evitar doble liberacion
            Queue(const Queue&) = delete;
            Queue& operator=(const Queue&) = delete;

            ~Queue() { clear(); }

            // Encola al final
            void enqueue(T value) {
                // Crear el nuevo nodo moviendo el valor del parametro hacia el nodo
                Node* node = nullptr;
                try { node = new Node(std::move(value)); }
                catch (const std::bad_alloc&) { throw MemoryError(); }
                
                // Si la cola esta vacia 
                if (!first_) first_ = last_ = node;
                else {
                    // Se añade al final
                    last_->next = node;
                    last_ = node;
                }
                ++size_; // Se aumenta el tamaño de la cola
            }

            // Saca el primer elemento de la cola y lo devuelve
            T dequeue() {
                // Si la cola esta vacia lanzamos la excepcion
                if (!first_) throw EmptyStructureError("dequeue sobre una cola vacia");

                // Guardamos la direccion del nodo a eliminar en un puntero auxiliar
                Node* node = first_;
                // Movemos el valor del nodo a una variable auxiliar
                T value = std::move(node->data);

                // Movemos el puntero first a que apunte al siguiente
                first_ = first_->next;
                // si la cola esta vacia apuntamos last a null
                if (!first_) last_ = nullptr;
                delete node; // Eliminamos el nodo
                --size_; // Decrementamos el tamaño de la cola
                return value;
            }

            // Consulta el primero sin sacarlo (colas normales)
            T& front() {
                // Si la cola esta vacia lanzamos una excepcion
                if (!first_) throw EmptyStructureError("front sobre una cola vacia");
                return first_->data;
            }

            // Consulta el primero sin sacarlo (colas constantes)
            const T& front() const {
                // Si la cola esta vacia lanzamos una excepcion
                if (!first_) throw EmptyStructureError("front sobre una cola vacia");
                return first_->data;
            }

            bool empty() const { return first_ == nullptr; } // Verificar cola vacia
            std::size_t size() const { return size_; } // Devuelve el tamaño de la cola

            // Limpia la cola
            void clear() {
                while (first_)
                {
                    Node* next = first_->next;
                    delete first_;
                    first_ = next;
                }
                last_ = nullptr;
                size_ = 0;
            }
    };
}
