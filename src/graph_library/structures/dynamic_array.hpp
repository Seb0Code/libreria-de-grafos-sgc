#pragma once

#include <cstddef>
#include <utility>
#include <new>

#include "graph_library/core/graph_errors.hpp"

// Las estructuras pertenecen (tienen) a el mismo espacio de nombre
namespace graph_library
{
    // Estructura de Arreglo dinamico propio 
    template <typename T>
    class DynamicArray {
        private: 
            
            // Cantidad maxima de elementos que se pueden guardar en base al tamaño del dato
            // que guarde el array
            static std::size_t max_elements() {
                return static_cast<std::size_t>(-1) / sizeof(T);
            }

            // Duplica la capacidad del arreglo comenzando en 4 si esta vacio
            void grow() {
                // Calculamos el tamaño de la nueva capacidad
                std::size_t new_capacity = (capacity_ == 0) ? 4 : capacity_ * 2;

                // Si se desbordo la memoria lanzamos una excepcion
                if (capacity_ != 0 && new_capacity / 2 != capacity_) {
                    throw CapacityError("DynamicArray: desbordamiento de capacidad");
                }
                reserve(new_capacity); // Se reserva la nueva capcidad
            }

            T* data_;
            std::size_t size_;
            std::size_t capacity_;
            
        public:
            // Constructor de Array vacio
            DynamicArray() : data_(nullptr), size_(0), capacity_(0) {}

            // Crea 'count' elementos con el mismo valor 
            DynamicArray(std::size_t count, const T& value) : DynamicArray() {
                reserve(count); // Reservamos la cantidad de elementos
                // Llenamos sus elementos con el valor pasado
                for (std::size_t i = 0; i < count; ++i) {
                    data_[i] = value;
                }
                size_ = count; // Actualizamos el tamaño
            }

            // Constructor de copia profunda
            // Resrva la misma cantidad de memoria y copia uno a uno los elementos
            DynamicArray(const DynamicArray& other) : DynamicArray() {
                reserve(other.size_); // reserva memoria
                // Copia uno a unos los elementos
                for (std::size_t i = 0; i < other.size_; ++i) {
                    data_[i] = other.data_[i];
                }
                size_ = other.size_;
            }

            // Constructor de movimiento
            // Toma los valores del otro array y lo deja sin nada
            DynamicArray(DynamicArray&& other) noexcept
                : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
                other.data_ = nullptr;
                other.size_ = 0;
                other.capacity_ = 0;
            }

            // Operador de asignación (sirve para copia y para movimiento)
            // Crea una copia del otro valor y intercambia sus valores
            // Luego se elimina esa copia
            DynamicArray& operator=(DynamicArray other) noexcept {
                swap(other);
                return *this;
            }

            ~DynamicArray() { delete[] data_; }

            // Intercambia los valores entre arrays
            void swap(DynamicArray& other) noexcept {
                std::swap(data_, other.data_);
                std::swap(size_, other.size_);
                std::swap(capacity_, other.capacity_);
            }

            // Agrega al final. Recibe por valor: si 'value' es un elemento del propio
            // arreglo, la copia ya se hizo antes de que una realocacion lo invalide.
            void push_back(T value) {
                // Si se lleno el array se duplica (crece el array)
                if (size_ == capacity_) grow();
                // Movemos el valor a esa posicion
                data_[size_] = std::move(value);
                ++size_;
            }

            // Quita el ultimo elemento
            void pop_back() {
                // Array vacio
                if (size_ == 0) {
                    throw EmptyStructureError("pop_back sobre un arreglo vacio");
                }
                --size_;
                data_[size_] = T(); // libera recursos que pudiera tener el elemento
            }

            // Consultar un indice (SIN verificacion) 
            T& operator[](std::size_t index) { return data_[index]; }
            const T& operator[](std::size_t index) const { return data_[index]; }

            // * Se recomienda usar at
            // Consultar un indice (con verificacion) // Devuelve una referencia modificable
            T& at(std::size_t index) {
                // Si el indice no existe
                if (index >= size_) {
                    throw OutOfRangeError("indice fuera de rango en DynamicArray");
                }
                return data_[index];
            }

            // Lo mismo pero devuelve una referencia constante (no modificable)
            const T& at(std::size_t index) const {
                // Si el indice no existe
                if (index >= size_) {
                    throw OutOfRangeError("indice fuera de rango en DynamicArray");
                }
                return data_[index];
            }

            // Consulta el ultimo elemento y devuelve una referencia de ese elemento (modificable)
            T& back() {
                // Acceder a un arreglo vacio
                if (size_ == 0) throw EmptyStructureError("back sobre un arreglo vacio");
                return data_[size_ - 1];
            }

            // Igual para arrays constantes
            const T& back() const {
                if (size_ == 0) throw EmptyStructureError("back sobre un arreglo vacio");
                return data_[size_ - 1];
            }

            // Consulta la cantidad ocupada
            std::size_t size() const { return size_; }

            // Consulta la capcidad
            std::size_t capacity() const { return capacity_; }

            // Consulta si esta vacio
            bool empty() const { return size_ == 0; }

            // Vacia el arreglo pero conserva la memoria reservada
            void clear() {
                for (std::size_t e = 0; e < size_; ++e) {
                    data_[e] = T();
                }
                size_ = 0;
            }

            // Reserva espacio para al menos 'new_capacity' elementos
            void reserve(std::size_t new_capacity) {
                // Si queremos reservar una capacidad menor a la capacidad actual
                // No se resrva nada porque como tal ya esta reservada
                if (new_capacity <= capacity_) return;
                // Si la nueva capcidad supera la cantidad maxima de elementos 
                // lanzamos una excepcion
                if (new_capacity > max_elements()) {
                    throw CapacityError("DynamicArray: tamanio solicitado demasiado grande");
                }

                // Reservamos memoria para la nueva capacidad
                T* new_data = nullptr;
                try { new_data = new T[new_capacity]; }
                catch (const std::bad_alloc&) { throw MemoryError(); }

                // Intenamos mover (o copiar si puede arrojar excepciones) los elementos
                // al nuevo contenedor
                try {
                    for (std::size_t i = 0; i < size_; ++i) {
                        new_data[i] = std::move_if_noexcept(data_[i]);
                    }
                }
                // Atrapamos cualquier tipo de excepcion de un posible error a la hora de 
                // mover los datos del array viejo al array nuevo
                catch (...) {
                    // Si ocurrio algo eliminamos el nuevo array
                    delete[] new_data;
                    throw; // Lanazamos la misma excepcion que atrapamos (no sabemos cual fue)
                }

                delete[] data_; // Borramos el array viejo
                data_ = new_data; // Reasignamos el puntero al primer elemento
                capacity_ = new_capacity; // actualizamos la capcidad
            }

            // Devuelven punteros que nos pueden permitir recorrer de forma iterativa
            T* begin() { return data_; }
            T* end() { return data_ + size_; }

            // Igual para un dynamic_array constante
            const T* begin() const { return data_; }
            const T* end() const { return data_ + size_; }
        
    };
}
