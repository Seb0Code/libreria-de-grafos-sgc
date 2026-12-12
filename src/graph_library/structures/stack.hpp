#pragma once

#include <cstddef>
#include <utility>
#include <new>

#include "graph_library/core/graph_errors.hpp"

// Las estructuras pertenecen (tienen) a el mismo espacio de nombre
namespace graph_library
{
    // Estructura Pila
    // Se usa std::move con el objetivo de no realizar copias de los datos a fin de consumir
    // la menor cantidad de recursos, debido a que nos permite mover los valores (informacion)
    // en vez de copiarla
    template <typename T>
    class Stack {
        private:

            // Estructura node privada
            // Dado que todas las estructuras pertenecen al mismo espacio de nombre 
            // se se crea la estructura de cada una de forma privada
            struct Node {
                T data;
                Node* next;

                explicit Node(T value) : data(std::move(value)), next(nullptr) {}
            };

            Node* top_;
            std::size_t size_;

        public:
            // Constructor de pila vacia
            Stack() : top_(nullptr), size_(0) {}

            // Se prohibe la copia para evitar doble liberacion
            Stack(const Stack&) = delete;
            Stack& operator=(const Stack&) = delete;

            // Destructor
            ~Stack() { clear(); }

            // Insertar a la pila
            void push(T value) {
                // Crear un nuevo nodo en el tope
                Node* node = nullptr;
                try { node = new Node(std::move(value)); }
                catch (const std::bad_alloc&) { throw MemoryError(); }
                
                node->next = top_;
                top_ = node;
                // Aumentamos el tamano de la pila
                ++size_;
            }

            // Saca el tope y devuelve el dato almacenado
            T pop() {
                // Si la pila esta vacia lanzamos una excepcion
                if (!top_) {
                    throw EmptyStructureError("pop sobre una pila vacia");
                }

                // Si no, guardamos la direccion del nodo en otro puntero para eliminarlo luego
                Node* node = top_;
                // Movemos el valor almacenado en el nodo a una variable de salida
                T value = std::move(node->data);
                // Actualizamos la direccion del tope y eliminamos el nodo
                top_ = node->next;
                delete node;
                // Decrementamos el tamano de la pila y retornamos el valor de salida
                --size_;
                return value;
            }

            // Consulta el tope sin sacarlo y por referencia para evitar duplicados
            // (Se usa para pilas normales)
            T& top() {
                // Si la pila esta vacia lanzamos una excepcion
                if (!top_) throw EmptyStructureError("top sobre una pila vacia");
                return top_->data;
            }

            // Consulta el tope sin sacarlo y por referencia para evitar duplicados
            // (Se usa para pilas constantes)
            const T& top() const {
                // Si la pila esta vacia lanzamos una excepcion
                if (!top_) throw EmptyStructureError("top sobre una pila vacia");
                return top_->data;
            }

            // Verificar si la pila esta vacia
            bool empty() const { return top_ == nullptr; }
            // Retorna el tamano de la pila
            std::size_t size() const { return size_; }

            // Limpiar la pila
            void clear() {
                while (top_)
                {
                    Node* next = top_->next;
                    delete top_;
                    top_ = next;
                }
                size_ = 0;
            }
    };
}
