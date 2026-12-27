cmake_minimum_required(VERSION 3.26)
project(siqad_parent LANGUAGES CXX)

# SiQAD builds the plugins from a C++17 parent project.
set(CMAKE_CXX_STANDARD 17)
set(SIQAD_PLUGINS_ROOT sqplugins)
enable_testing()
add_subdirectory(../.. mnt-siqad-plugins)

if(NOT CMAKE_CXX_STANDARD EQUAL 17)
  message(FATAL_ERROR "The plugins changed the parent C++ standard")
endif()
get_target_property(plugin_standard quicksim CXX_STANDARD)
if(NOT plugin_standard EQUAL 20)
  message(FATAL_ERROR "QuickSim must build with C++20")
endif()
