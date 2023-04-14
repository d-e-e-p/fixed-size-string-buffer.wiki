cmake_minimum_required(VERSION 3.15...3.22)

project(facto LANGUAGES CXX)


# ---- Settings --------
set (ENABLE_CLANG_TIDY ON)
set (ENABLE_CPPCHECK ON)

# --- Import tools ----
include(../cmake/common.cmake)

# ---- Create standalone executables ----

file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../source/*.cpp)
file(GLOB targets CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp)

add_library(${PROJECT_NAME} STATIC ${sources})
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 17 )
set_target_warnings(${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PRIVATE "../include")


foreach(tgt ${targets})
    get_filename_component(target ${tgt} NAME_WE)
    message(INFO " adding target ${target} from ${tgt}")
    add_executable(${target} ${tgt})
    set_target_properties(${target} PROPERTIES CXX_STANDARD 17 )
    set_target_warnings(${target})
    target_include_directories(${target} PRIVATE "../include")
    target_link_libraries(${target} ${PROJECT_NAME})
endforeach()


enable_sanitizer("Address")





