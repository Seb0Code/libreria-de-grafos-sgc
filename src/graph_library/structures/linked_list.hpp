#pragma once

#include <cstddef>
#include <utility>
#include <new>
#include "graph_library/core/graph_errors.hpp"

namespace graph_library
{
    // Lista simplemente enlazada con puntero a la cola (insercion al final en O(1)).
    // Se usa para las listas de vecinos de cada vertice en AdjacencyList.
    // En lugar de buscar por "==" (como en las clases), recibe un predicado
    // (por ejemplo una lambda), asi sirve para cualquier tipo de dato.
    template <typename T>
    class LinkedList {
        private:
            // El nodo es privado: nadie fuera de la lista puede tocar punteros internos
            struct Node
            {
                T data;
                Node* next;

                explicit Node(T value) : data(std::move(value)), next(nullptr) {}
            };

            // Desconecta y libera 'el puntero current 
            // Su nodo anterior es la direccion de previous, o nullptr si es head
            void unlink(Node* previous, Node* current) {
                // Si este nodo tiene puntero anterior 
                // Desconectamos el puntero current de la lista apuntando su anterior al siguiente
                if (previous) previous->next = current->next;
                else head_ = current->next; // Si no (current = head) movemos head al siguiente nodo

                // Si solo habia un nodo o era el ultimo 
                if (current == tail_) tail_ = previous; // Apuntamos tail al nodo anterior

                // Eliminamos el nodo y decrementamos el tamaño de la lista
                delete current;
                --size_;
            }

            Node* head_;
            Node* tail_;
            std::size_t size_;

        public:
            LinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

            // Copia profunda (constructor de copia)
            // Construye una lista basada en otra
            LinkedList(const LinkedList& other) : LinkedList() {
                for (Node* current = other.head_; current; current = current->next) {
                    insert_back(current->data);
                }
            }

            // Construtor para std::move 
            // Roba los nodos de la otra lista y al deja vacía
            LinkedList(LinkedList&& other) noexcept
                : head_(other.head_), tail_(other.tail_), size_(other.size_) {
                other.head_ = nullptr;
                other.tail_ = nullptr;
                other.size_ = 0;
            }

            // Operador de asignacion 
            // Realiza un swap entre la copia de la lista que se va a asignar 
            // Luego elimina la cpia (contiene los valores viejos de la lista actual)
            LinkedList& operator=(LinkedList other) noexcept {
                swap(other);
                return *this; // retorna esta lista luego del swap
            }

            ~LinkedList() { clear(); }

            // intercambia dos listas
            void swap(LinkedList& other) noexcept {
                std::swap(head_, other.head_);
                std::swap(tail_, other.tail_);
                std::swap(size_, other.size_);
            }

            void insert_front(T value) {
                //Crear e insertar al incio
                
                Node* node = nullptr;
                try { node = new Node(std::move(value)); }
                catch (const std::bad_alloc&) { throw MemoryError(); }

                node->next = head_;
                head_ = node;
                // Si la lista estaba vacia se reasigna tail
                if (!tail_) tail_ = node;
                ++size_; // Aumentar cantidad de elementos
            }

            void insert_back(T value) {
                
                Node* node = nullptr;
                try { node = new Node(std::move(value)); }
                catch (const std::bad_alloc&) { throw MemoryError(); }

                // Si la lista esta vacia
                if (!tail_) head_ = tail_ = node;
                // Si no se inserta al final
                else {
                    tail_->next = node;
                    tail_ = node;
                }
                ++size_; // Aumentar cantidad de elementos
            }

            // Busca el primer elemento que cumpla el predicado. Devuelve nullptr si no hay.
            template <typename Predicate>
            T* find_if(Predicate predicate) {
                // Recorre la lista y si cumple la condicion retorna su direccion
                for (Node* current = head_; current; current = current->next) {
                    if (predicate(current->data)) return &current->data; // Encontrado
                }
                return nullptr; // No encontrado
            }

            // Para funciones donde se pase la lista como constante
            template <typename Predicate>
            const T* find_if(Predicate predicate) const {
                // Recorre la lista y si cumple la condicion retorna su direccion
                for (const Node* current = head_; current; current = current->next) {
                    if (predicate(current->data)) return &current->data; // encontrado
                }
                return nullptr; // No encontrado
            }

            // Elimina el primer elemento que cumpla la condicion
            template <typename Predicate>
            bool remove_first_if(Predicate predicate) {
                // Punteros del recorrido
                Node* previous = nullptr;
                Node* current = head_;

                // Se recorre la lista
                while (current) {
                    // Si el dato cumple la condicion
                    if (predicate(current->data)) {
                        // Solo se elimina ese dato y finaliza la funcion devolviendo true
                        unlink(previous, current); 
                        return true;
                    }
                    // Avanzamos
                    previous = current;
                    current = current->next;
                }
                // Si no encontro retorna false
                return false;
            }

            // Elimina TODOS los elementos que cumplan la condición
            // Además devuelve cuantos elimino
            template <typename Predicate>
            std::size_t remove_all_if(Predicate predicate) {
                // Cantidad de datos removidos (inicializada en 0)
                std::size_t removed = 0;

                // Punteros de control
                Node* previous = nullptr;
                Node* current = head_;

                // Se recorre la lista
                while (current) {
                    // Guardar refrencia al siguiente
                    Node* next = current->next;

                    // Si el dato cumple la condicion
                    if (predicate(current->data)) {
                        unlink(previous, current); // Eliminamos el nodo
                        ++removed; // Aumentamos la cantidad de removidos
                    }
                    // Si no actualizamos el previous (porque anvanzo)
                    else previous = current;

                    // Avanzar al siguiente
                    current = next;
                }
                return removed; // Retornar cantidad de removidos
            }

            // Recorre la lista aplicando 'function' a cada elemento s
            template <typename Function>
            void for_each(Function function) {
                for (Node* current = head_; current; current = current->next) {
                    function(current->data);
                }
            }

            // Para funciones donde se pase la lista como constante
            template <typename Function>
            void for_each(Function function) const {
                for (const Node* current = head_; current; current = current->next) {
                    function(current->data);
                }
            }

            // Consultar el tamaño de la lista
            std::size_t size() const { return size_; }
            // Verificar lista vacia
            bool empty() const { return size_ == 0; }

            // Limpiar la lista
            void clear() {
                Node* current = head_; // puntero auxiliar
                //  Eliminamos todos los valores
                while (current) {
                    Node* next = current->next;
                    delete current;
                    current = next;
                }
                // reseteamos los atributos
                head_ = tail_ = nullptr;
                size_ = 0;
            }
    };
}
