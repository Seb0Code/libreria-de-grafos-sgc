#pragma once

#include <limits>
#include <cstddef>
#include <type_traits>
#include <cmath>

// Espacio de nombres de la libreria de grafos
namespace graph_library
{
    // Alias con significado para size_t 
    using VertexId = std::size_t;

    // Valor maximo posible que podemos asignar como identificador de un vertice
    inline constexpr VertexId max_vertex_id = std::numeric_limits<VertexId>::max();

    // Opciones del tipo de grafo en cuanto a su direccion
    enum class GraphDirection { directed, undirected };

    // Tipos de politicas establecidas para los valores de peso de las aristas
    enum class WeightPolicy { positive, non_negative, signed_values };

    // Opciones del tipo de grafo en base a si tiene  o no pesos sus aristas
    enum class GraphWeighting { weighted, unweighted};

    // Tipo de dato que almacena la configuracion o la informacion de los tipos de grafos
    struct GraphConfig
    {
        GraphWeighting weighting = GraphWeighting::unweighted;
        GraphDirection direction = GraphDirection::undirected;
        // Solo se usa si el grafo es ponderado (weighting)
        WeightPolicy weight_policy = WeightPolicy::non_negative;
    };

    // Tipo de dato con concepto/validaciones: Solo acepta tipos de datos que cumplan 
    // con la condicion de ser aritmeticos y que no sean bool
    template <typename W>
    concept Weight = std::is_arithmetic_v<W> && !std::is_same_v<W, bool>;

    // Tipo de dato Arista: Este tipo de dato se conforma por un id_vertice(size_t)
    // y un peso (es solo entero o punto flotante)
    template <Weight WeightType>
    struct Edge { VertexId destination; WeightType weight; };


    // Valida si un peso es un numero finito
    template <Weight W>
    bool is_finite_weight(W weight) { return std::isfinite(weight); }

    // Valida si un peso es valido
    template <Weight W>
    bool is_valid_weight(W weight, WeightPolicy policy) { 

        // Verificar si es un numero finito
        if (!is_finite_weight(weight)) return false;

        // Realizar un switch case para retornar el valor booleano dependiendo de la politica
        switch (policy) {
        // Devolvemos true solo si el numero es mayor o igual a 0
        case WeightPolicy::non_negative:
            return weight >= 0;
        
        // Devolvemos true solo si el numero es mayor a 0
        case WeightPolicy::positive:
            return weight > 0;
    
        // DEvolvemos siempre true ya que se permiten todos los numeros
        case WeightPolicy::signed_values:
            return true;
        }

        // si ocurre un error devolvemos false 
        return false;
    }
}