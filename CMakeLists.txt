# Using the same minimum as the godot-cpp project
cmake_minimum_required(VERSION 3.17)

# Silence unused variable warning when specified from toolchain
if(CMAKE_C_COMPILER)
endif()

set(LIBNAME "hfmkg")
set(GODOT_PROJECT_DIR "project" CACHE STRING "The directory of a Godot project folder")
set(GODOTCPP_API_VERSION "4.3" CACHE STRING "Godot API version to target")
option(GODOTCPP_DISABLE_EXCEPTIONS "Disable exception handling in godot-cpp" OFF)

# Make sure all the dependencies are satisfied
find_package(Python3 3.4 REQUIRED)
find_package(Git REQUIRED)

# Ensure godot-cpp submodule has been updated
if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/godot-cpp/src")
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive -- godot-cpp
        WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}"
        RESULT_VARIABLE GIT_SUBMODULE_RESULT
    )
    if(NOT GIT_SUBMODULE_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to initialize the godot-cpp submodule.")
    endif()
endif()
add_subdirectory(godot-cpp)

# When compiling for emscripten, this toolchainhack needs to be included.
# set(CMAKE_PROJECT_<project-name>_INCLUDE ${godot-cpp_SOURCE_DIR}/cmake/emsdkHack.cmake)

# Create the gen directory at configure time so IDEs can see generated headers immediately after generate_bindings
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/godot-cpp/gen/include")

# Add godot-cpp's module path and include the exported functions.
# This is made available for documentation generation
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${godot-cpp_SOURCE_DIR}/cmake")
include(GodotCPPModule)

# The godot-cpp target has some of useful properties attached that can be retrieved like so.
get_target_property(GODOTCPP_SUFFIX godot::cpp GODOTCPP_SUFFIX)
get_target_property(GODOTCPP_PLATFORM godot::cpp GODOTCPP_PLATFORM)

# Now we can specify our own project which will inherit any global cmake properties or variables that have been defined.
project(hfmkg
    VERSION 1.0
    DESCRIPTION "HFMKG Godot GDExtension"
    LANGUAGES CXX
)

file(GLOB HFMKG_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Enemies/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Game/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Inventario/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Items/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/mapa/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Player/*.cpp"
)

add_library(${LIBNAME} SHARED ${HFMKG_SOURCES})

if(WIN32)
    set(HFMKG_LIBRARY_PREFIX "")
else()
    set(HFMKG_LIBRARY_PREFIX "lib")
endif()

# Fetch a list of the xml files to use for documentation and add to our target
file(GLOB_RECURSE DOC_XML LIST_DIRECTORIES NO CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/doc_classes/*.xml")

# conditionally add doc data to compile output
if(DOC_XML AND GODOTCPP_TARGET MATCHES "editor|template_debug")
    target_doc_sources(${LIBNAME} "${DOC_XML}")
endif()

target_include_directories(${LIBNAME} PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/src/Enemies"
    "${PROJECT_SOURCE_DIR}/src/Game"
    "${PROJECT_SOURCE_DIR}/src/Inventario"
    "${PROJECT_SOURCE_DIR}/src/Items"
    "${PROJECT_SOURCE_DIR}/src/mapa"
    "${PROJECT_SOURCE_DIR}/src/Player"
    "${PROJECT_SOURCE_DIR}/thirdparty/DeSiGNAR-4.0.0/include"
)
target_link_libraries(${LIBNAME} PRIVATE godot-cpp)

set_target_properties(${LIBNAME}
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"
    LIBRARY_OUTPUT_DIRECTORY "$<1:${PROJECT_SOURCE_DIR}/bin/${GODOTCPP_PLATFORM}>"
    PREFIX "${HFMKG_LIBRARY_PREFIX}"
    OUTPUT_NAME "${LIBNAME}${GODOTCPP_SUFFIX}"
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

set(GODOT_PROJECT_BINARY_DIR "${PROJECT_SOURCE_DIR}/${GODOT_PROJECT_DIR}/bin/${GODOTCPP_PLATFORM}")

add_custom_command(TARGET ${LIBNAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${GODOT_PROJECT_BINARY_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:${LIBNAME}>"
        "${GODOT_PROJECT_BINARY_DIR}/$<TARGET_FILE_NAME:${LIBNAME}>"
)
