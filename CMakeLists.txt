# install cmake
cmake_minimum_required(VERSION 3.15...3.22)
include(cmake/common.cmake)

# ---- Setup project -------
project(${PROJECT} 
    LANGUAGES ${LANGUAGE}
    VERSION ${VERSION} 
    DESCRIPTION ${DESCRIPTION} 
    HOMEPAGE_URL ${HOMEPAGE_URL}
)
common_compiler_settings()

# ---- Create install package ----- ----
file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*/*.cpp)
add_library(${PROJECT_NAME} STATIC ${sources})
set_target_properties(${PROJECT_NAME} PROPERTIES CXX_STANDARD 17 )
target_include_directories(${PROJECT_NAME} PRIVATE "include")
target_include_directories(${PROJECT_NAME} PUBLIC  
    $<INSTALL_INTERFACE:include>  # <prefix>/include/mylib
)

