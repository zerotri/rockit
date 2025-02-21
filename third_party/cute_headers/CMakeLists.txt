project(cuteheaders)
include(FetchContent)
find_package(Git REQUIRED)

FetchContent_Declare( ${PROJECT_NAME}
        GIT_REPOSITORY https://github.com/RandyGaul/cute_headers
        GIT_TAG master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_GetProperties(${PROJECT_NAME})

if (NOT cuteheaders_POPULATED)
    FetchContent_MakeAvailable(${PROJECT_NAME})

    file(GLOB cute_headers "${cuteheaders_SOURCE_DIR}/*.h")

    add_library(cuteheaders INTERFACE)
    target_include_directories(cuteheaders INTERFACE
            $<BUILD_INTERFACE:${cuteheaders_SOURCE_DIR}>
            $<INSTALL_INTERFACE:include/cute>)

    add_library(cute::cuteheaders ALIAS cuteheaders)

    install(TARGETS cuteheaders
            EXPORT cuteheadersConfig
            PUBLIC_HEADER DESTINATION include/cute)

    install(FILES
            ${cute_headers} DESTINATION include/cute)

    install(EXPORT cuteheadersConfig
            DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/cuteheaders"
            NAMESPACE cute:: )

endif()

target_include_directories( ${PARENT_PROJECT_NAME} PUBLIC ${cuteheaders_INCLUDE_DIRS} )
target_link_libraries( ${PARENT_PROJECT_NAME} PUBLIC cute::cuteheaders )