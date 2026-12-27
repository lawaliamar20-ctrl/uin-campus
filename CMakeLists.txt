cmake_minimum_required(VERSION 3.25)

project(UINCampus
    VERSION 0.1.0
    DESCRIPTION "Système de gestion académique de l'UIN"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
file(MAKE_DIRECTORY "${PROJECT_BINARY_DIR}/generated/uincampus")

configure_file(
    "${PROJECT_SOURCE_DIR}/cmake/config.hpp.in"
    "${PROJECT_BINARY_DIR}/generated/uincampus/config.hpp"
    @ONLY
)
option(UIN_ACTIVER_SANITIZERS
    "Activer AddressSanitizer et UBSan" OFF
)

add_library(uincampus_options INTERFACE)

target_compile_features(uincampus_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(uincampus_options INTERFACE /W4 /permissive-)
else()
    target_compile_options(uincampus_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    )
endif()

if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(uincampus_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer
    )
    target_link_options(uincampus_options INTERFACE
        -fsanitize=address,undefined
    )
endif()
add_library(uincampus_core
    src/version.cpp
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
    src/note.cpp
    src/ue.cpp
    src/etudiant.cpp
    src/promotion.cpp
    src/matricule.cpp
)
add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_BINARY_DIR}/generated

)


target_link_libraries(uincampus_core PRIVATE uincampus_options)

add_executable(uin-campus app/main.cpp)

target_link_libraries(uin-campus PRIVATE
    uin::core
    uincampus_options
)
include(GNUInstallDirs)

install(TARGETS uincampus_core
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(TARGETS uin-campus
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY include/uincampus
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(FILES "${PROJECT_BINARY_DIR}/generated/uincampus/config.hpp"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/uincampus"
)
