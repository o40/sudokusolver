cmake_minimum_required(VERSION 3.28.0)
project(SudokuStepByStepSolver VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)

# Find the required wxWidgets components
find_package(wxWidgets REQUIRED COMPONENTS core base)

# Include wxWidgets macros and settings
include(${wxWidgets_USE_FILE})

add_executable(SudokuStepByStepSolver src/guiapplication.cpp src/gridfuncs.cpp)
include_directories("${PROJECT_SOURCE_DIR}/include")

target_link_libraries(SudokuStepByStepSolver ${wxWidgets_LIBRARIES})

add_executable(sudokusolver_cli src/cliapplication.cpp src/gridfuncs.cpp)



include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.11.0  # Use the latest stable release or your preferred version
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(grid_tests tests/grid_tests.cpp src/gridfuncs.cpp)
target_link_libraries(grid_tests GTest::gtest_main)

target_include_directories(grid_tests PRIVATE ${PROJECT_SOURCE_DIR}/include)

include(GoogleTest)
gtest_discover_tests(grid_tests)