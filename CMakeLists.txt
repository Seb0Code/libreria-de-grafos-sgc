cmake_minimum_required(VERSION 3.20)
project(graph_library VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Libreria header-only: solo expone la carpeta src/
add_library(graph_library INTERFACE)
target_include_directories(graph_library INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(graph_library INTERFACE cxx_std_20)

# Opcional: AddressSanitizer + UBSan en los tests.
option(GRAPH_SANITIZE "Compilar los tests con AddressSanitizer y UBSan" OFF)

enable_testing()

# Cada archivo de prueba tiene su propio ejecutable y entrada en CTest.
function(add_graph_test target source)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
        message(STATUS "No se encuentra la prueba local ${source}; se omite ${target}")
        return()
    endif()

    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE graph_library)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    if(GRAPH_SANITIZE)
        target_compile_options(${target} PRIVATE -g -fsanitize=address,undefined)
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    endif()

    add_test(NAME ${target} COMMAND ${target})
endfunction()

# ---- Pruebas ----
add_graph_test(test_smoke          tests/smoke_test.cpp)
add_graph_test(test_graph          tests/test_graph.cpp)
add_graph_test(test_dijkstra       tests/test_dijkstra.cpp)
add_graph_test(test_algorithms     tests/test_algorithms.cpp)
add_graph_test(test_linked_list    tests/test_linked_list.cpp)
add_graph_test(test_representations tests/test_representations.cpp)
add_graph_test(test_traversal      tests/test_trasversal.cpp)

# Programa interactivo principal. Los cuatro ejemplos basicos se compilan por separado.
add_executable(graph_interactive src/examples/interactive_graph.cpp)
# El ejecutable se genera en bin/, junto a los datos de prueba
set_target_properties(graph_interactive PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_CURRENT_SOURCE_DIR}/bin>")
target_link_libraries(graph_interactive PRIVATE graph_library)
if(MSVC)
    target_compile_options(graph_interactive PRIVATE /W4)
else()
    target_compile_options(graph_interactive PRIVATE -Wall -Wextra -Wpedantic)
endif()