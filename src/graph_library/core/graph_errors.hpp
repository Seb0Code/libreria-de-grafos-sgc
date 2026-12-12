#pragma once

#include <exception>

namespace graph_library
{
    // Clase base de todos los errores de la libreria
    // Esta clase hereda de std::exception para capturar excepciones con try catch
    // como se hace en el estandar de c++
    // Esta clase crea etiquetas de texto con mensajes para que cuando algo falle
    // se lance un objeto con el mensaje y el tipo de error y asi el desarrollador
    // sepa que fue lo que pasó
    class GraphError : public std::exception {
        private:
            // Mensaje que se va a lanzar cuando ocurra un error
            const char* message_;

        public:
            // Constructor explicito de GraphError para crear un mensaje en base al 
            // mensaje que le entreguen sus clases hijas
            // Se usa noexcept para prometer que esta funcion no lanzara otra excepcion
            explicit GraphError(const char* message) noexcept : message_(message) {}

            // Sobreescribimos con override el metodo de la funcion what que ya
            // trae consigo la libreria exception para devolver nuestro mensaje
            // Se usa noexcept para prometer que esta funcion no lanzara otra excepcion
            const char* what() const noexcept override { return message_; }
    };

    // Tipo de Error: Indice o posicion fuera de los limites de una estructura
    class OutOfRangeError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit OutOfRangeError(const char* message = "indice fuera de rango") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: Se intento leer o sacar un elemento de una estructura vacia
    class EmptyStructureError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit EmptyStructureError(const char* message = "la estructura esta vacia") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: El identificador no corresponde a un vertice existente
    class InvalidVertexError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit InvalidVertexError(const char* message = "el vertice no existe") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: La arista no existe, ya existe o no es valida (por ejemplo, un bucle no permitido)
    class InvalidEdgeError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit InvalidEdgeError(const char* message = "arista invalida") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: El peso no cumple la politica del grafo (negativo, cero, NaN, infinito...)
    class InvalidWeightError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit InvalidWeightError(const char* message = "peso invalido") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: Se agoto un limite de almacenamiento (por ejemplo, el rango de VertexId)
    class CapacityError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit CapacityError(const char* message = "capacidad maxima superada") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: Hay un ciclo de peso total negativo alcanzable desde el vertice inicial
    // Esto causa que no exista un 'camino mas corto' (siempre se podria disminuir dando vueltas sin limite)
    class NegativeCycleError : public GraphError {
        public:
            // Construimos el mensaje por defecto o si el desarrollador envia un mensaje
            // como parametro se construye un GraphError con ese mensaje
            explicit NegativeCycleError(const char* message = "ciclo de peso negativo") noexcept
                : GraphError(message) {}
    };

    // Tipo de Error: No hay memoria disponible 
    class MemoryError : public GraphError {
        public:
            explicit MemoryError(const char* message = "memoria insuficiente") noexcept
            : GraphError(message) {}
    };
}