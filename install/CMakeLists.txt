cmake_minimum_required(VERSION 3.15...3.22)

project(
  facto
  VERSION 1.1.0
  LANGUAGES CXX
  DESCRIPTION "Yet Another Fibonacci Implementation (YAFI)"
)

include(../cmake/common.cmake)

# ---- Create install package ----- ----
file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/../source/*.cpp)
add_library(${PROJECT_NAME} SHARED ${sources})
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 17 )
set_target_warnings(${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} PRIVATE "../include")
target_include_directories(${PROJECT_NAME} PUBLIC  
    $<INSTALL_INTERFACE:include>  # <prefix>/include/mylib
)

CPMAddPackage("gh:TheLartians/PackageProject.cmake@1.10.0")

packageProject(
  NAME ${PROJECT_NAME}
  VERSION ${PROJECT_VERSION}
  DESCRIPTION ${PROJECT_DESCRIPTION}
  NAMESPACE ${PROJECT_NAME}
  BINARY_DIR ${PROJECT_BINARY_DIR}
  INCLUDE_DIR ${PROJECT_SOURCE_DIR}/../include
  INCLUDE_DESTINATION include
)

