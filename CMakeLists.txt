cmake_minimum_required(VERSION 3.28.3)
project(HGFEM LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()

foreach(component IN ITEMS Model ElementCalculator Task)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${component}/CMakeLists.txt")
        message(FATAL_ERROR "Missing ${component}. Run git submodule update --init --recursive")
    endif()
    add_subdirectory(${component})
endforeach()

add_executable(Solution_main Solution_main.cpp)
target_link_libraries(Solution_main PRIVATE Task HGFEM::Model)


