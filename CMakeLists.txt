cmake_minimum_required(VERSION 3.21)
project(mnist_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)      # lets your editor understand the project

set(MNIST_SANITIZE "" CACHE STRING "Sanitizers to enable, e.g. address,undefined")
option(MNIST_DOUBLE "Use double instead of float (gradient checks)" OFF)
find_package(Threads REQUIRED)

file(GLOB LIB_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(mnist ${LIB_SOURCES})
target_include_directories(mnist PUBLIC include)
target_compile_options(mnist PUBLIC -Wall -Wextra -Wpedantic -Wshadow)
target_link_libraries(mnist PUBLIC Threads::Threads)
if(MNIST_SANITIZE)
  target_compile_options(mnist PUBLIC -fsanitize=${MNIST_SANITIZE} -fno-omit-frame-pointer)
  target_link_options(mnist PUBLIC -fsanitize=${MNIST_SANITIZE})
endif()
if(MNIST_DOUBLE)
  target_compile_definitions(mnist PUBLIC MNIST_DOUBLE)
endif()

# every apps/foo.cpp becomes an executable called foo
file(GLOB APP_SOURCES CONFIGURE_DEPENDS apps/*.cpp)
foreach(app ${APP_SOURCES})
  get_filename_component(name ${app} NAME_WE)
  add_executable(${name} ${app})
  target_link_libraries(${name} PRIVATE mnist)
endforeach()

enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(unit_tests ${TEST_SOURCES})
target_include_directories(unit_tests PRIVATE third_party)
target_link_libraries(unit_tests PRIVATE mnist)
add_test(NAME unit_tests COMMAND unit_tests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
