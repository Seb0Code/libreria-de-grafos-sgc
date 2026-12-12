# pragma once

// Este archivo es un encabezado paraguas que se encarga incluir todos los modulos o archivos
// de uso de la libreria, de modo que el suuario no deba incluirlos a mano
// Sino que solo incluya un solo archivo para un uso facil y practico de la libreria

// Core 
#include "graph_library/core/graph_errors.hpp"
#include "graph_library/core/graph_types.hpp"
#include "graph_library/core/graph_interface_rules.hpp"

// Estructuras
#include "graph_library/structures/dynamic_array.hpp"
#include "graph_library/structures/linked_list.hpp"
#include "graph_library/structures/min_priority_queue.hpp"
#include "graph_library/structures/queue.hpp"
#include "graph_library/structures/stack.hpp"

// Representaciones de grafos
#include "graph_library/representations/adjacency_list.hpp"
#include "graph_library/representations/adjacency_matrix.hpp"

// Recorridos
#include "graph_library/algorithms/traversal/bfs.hpp"
#include "graph_library/algorithms/traversal/dfs.hpp"

// Caminos mas cortos
#include "graph_library/algorithms/shortest_path/dijkstra.hpp"
#include "graph_library/algorithms/shortest_path/bellman_ford.hpp"

// Conectividad
#include "graph_library/algorithms/connectivity/connected_components.hpp"
#include "graph_library/algorithms/connectivity/cycle_detection.hpp"