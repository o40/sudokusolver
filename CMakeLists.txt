cmake_minimum_required(VERSION 3.28.0)
project(SudokuStepByStepSolver
    VERSION 0.1.0
    LANGUAGES C
    DESCRIPTION "A step-by-step Sudoku solver with CLI interface"
)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -march=native -mavx2 -msse4.2")

# Define source files
set(SOLVER_SOURCES
    method_singles.c
    method_hidden_singles.c
    method_pairs.c
    method_triplets.c
    method_quadruplets.c
    method_valueinonebox.c
    method_pointing.c
    method_xwing.c
    method_xywing.c
    method_forcingchain.c
    method_forcingchain2.c
    method_forcingchain3.c
    neighbors.c
)


# Create solver library
add_library(solver_lib STATIC ${SOLVER_SOURCES})
target_include_directories(solver_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Create executable
add_executable(solver main.c)
find_package(OpenMP REQUIRED)
target_link_libraries(solver PRIVATE solver_lib OpenMP::OpenMP_C)



