project(underworld)

set(CMAKE_CXX_FLAGS_DEBUG  "-g")

add_library(${PROJECT_NAME} MODULE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/underworld.cpp
        )
#add_dependencies(${PROJECT_NAME} raylib)
set_target_properties(${PROJECT_NAME} PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
        C_EXTENSIONS ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED 17
        CXX_EXTENSIONS ON
        )

target_link_libraries(${PROJECT_NAME} PUBLIC
        rockit
        )

target_include_directories(${PROJECT_NAME} PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        )