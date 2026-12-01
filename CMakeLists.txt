cmake_minimum_required(VERSION 3.16)
project(StudyFlow VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Logjika e aplikacionit (pa main) – përdoret nga programi dhe nga testet.
add_library(studyflow_core
  src/Task.cpp
  src/TaskManager.cpp
  src/Storage.cpp
  src/Filters.cpp
  src/Statistics.cpp
  src/Menu.cpp
)
target_include_directories(studyflow_core PUBLIC include)

add_executable(studyflow src/main.cpp)
target_link_libraries(studyflow PRIVATE studyflow_core)

enable_testing()
add_executable(studyflow_tests tests/test_main.cpp)
target_link_libraries(studyflow_tests PRIVATE studyflow_core)
add_test(NAME studyflow_tests COMMAND studyflow_tests)
