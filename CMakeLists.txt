cmake_minimum_required(VERSION 3.21)
project(ViceGarage CXX C)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "ViceGarage is x64 only (configure with -A x64)")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
# Static CRT: the game folder can hold its own vcruntime140.dll / msvcp140.dll,
# which a /MD build would pick up instead of the system ones.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# ViceHook (git submodule in external/vicehook). Only the ViceHook target is built from it:
# it gives us ViceHook.lib to link against. The DLL that actually runs is whatever
# ViceHook.dll is installed in the mods folder (see README.md).
set(VICEHOOK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/vicehook)
if(NOT EXISTS ${VICEHOOK_DIR}/CMakeLists.txt)
  message(FATAL_ERROR "external/vicehook is missing: run  git submodule update --init")
endif()
add_subdirectory(${VICEHOOK_DIR} vicehook EXCLUDE_FROM_ALL)

add_library(ViceGarage SHARED
  src/main.cpp
  src/property.cpp src/property_rules.cpp
  src/bays.cpp)
target_include_directories(ViceGarage PRIVATE
  src
  ${VICEHOOK_DIR}/sdk/inc)
target_link_libraries(ViceGarage PRIVATE ViceHook minhook)
set_target_properties(ViceGarage PROPERTIES SUFFIX ".asi")
target_compile_options(ViceGarage PRIVATE /W4 /utf-8 /bigobj)

# cmake --install build --config Release --prefix dist
install(TARGETS ViceGarage RUNTIME DESTINATION .)
