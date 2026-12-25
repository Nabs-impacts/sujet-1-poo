cmake_minimum_required(VERSION 3.25)

project(UINBibliotheque
    VERSION 1.0.0
    DESCRIPTION "Module Bibliothèque universitaire sur le socle UIN-Campus"
    LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(UIN_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

add_library(uincampus_options INTERFACE)
target_compile_features(uincampus_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(uincampus_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(uincampus_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(uincampus_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(uincampus_options INTERFACE
        -fsanitize=address,undefined)
endif()

add_library(uincampus_core
    src/version.cpp
    src/matricule.cpp
    src/personne.cpp
    src/etudiant.cpp
    src/enseignant.cpp
    src/campus.cpp)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(uincampus_core PRIVATE UIN_VERSION="${PROJECT_VERSION}")
target_compile_features(uincampus_core PUBLIC cxx_std_23)
target_link_libraries(uincampus_core PRIVATE uincampus_options)

add_subdirectory(modules/bibliotheque)
