cmake_minimum_required(VERSION 4.0)

project(schema-experiments LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

find_package(jsoncons REQUIRED)

add_executable(generate-model generate-model.cpp)
target_link_libraries(generate-model PRIVATE jsoncons::jsoncons)

add_custom_command(
    OUTPUT model.hpp
    COMMAND generate-model
    DEPENDS generate-model
    VERBATIM
    )
add_custom_target(model-header DEPENDS model.hpp)

add_library(model INTERFACE)
target_sources(model
  INTERFACE
    FILE_SET HEADERS
    BASE_DIRS
      ${CMAKE_CURRENT_BINARY_DIR}
    FILES
      ${CMAKE_CURRENT_BINARY_DIR}/model.hpp
)
add_dependencies(model model-header)

find_package(fmt REQUIRED)

add_executable(use-model use-model.cpp)
target_link_libraries(use-model PRIVATE model fmt::fmt)