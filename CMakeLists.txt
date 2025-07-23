cmake_minimum_required(VERSION 3.28.0)
project(SudokuStepByStepSolver
    VERSION 0.1.0
    LANGUAGES C CXX
    DESCRIPTION "A step-by-step Sudoku solver with GUI and CLI interfaces"
)

# Global settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -mavx2 -msse4.2")

add_compile_options(-fno-omit-frame-pointer)

# Dependencies
add_subdirectory(imports)
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

# Define source files
set(METHOD_SOURCES
    src/method_singles.cpp
    src/method_pairs.cpp
    src/method_triplets.cpp
    src/method_pointing.cpp
    src/method_hiddensingle.cpp
    src/method_neighbors.cpp
    src/method_xwing.cpp
    src/method_xywing.cpp
    src/method_forcingchain.cpp
    src/method_forcingchain2.cpp
    src/method_forcingchain3.cpp
    src/method_valueinonebox.cpp
    src/method_nishio.cpp
)

# Main library
add_library(methods SHARED ${METHOD_SOURCES})
target_include_directories(methods
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# GUI executable
add_executable(sudokusolver_gui src/guiapplication.cpp)
target_link_libraries(sudokusolver_gui
    PRIVATE
        methods
        ${wxWidgets_LIBRARIES}
)

find_package(OpenMP REQUIRED)

# CLI executable
add_executable(sudokusolver_cli src/cliapplication.cpp)
target_link_libraries(sudokusolver_cli
    PRIVATE
        methods
        OpenMP::OpenMP_CXX
)

# Testing
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.11.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tests
    tests/grid_tests.cpp
    tests/method_tests.cpp
    tests/neighbor_tests.cpp
)
target_link_libraries(tests
    PRIVATE
        methods
        GTest::gtest_main
)
target_include_directories(tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(tests)