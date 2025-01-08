#set(PARENT_PROJECT_NAME "${PROJECT_NAME}")

project(imgui)
include(ExternalProject)
find_package(Git REQUIRED)
include(FetchContent)

FetchContent_Declare(${PROJECT_NAME}
        GIT_REPOSITORY "https://github.com/ocornut/imgui"
        GIT_TAG "master"
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(${PROJECT_NAME})
FetchContent_GetProperties(${PROJECT_NAME})

target_sources(${PARENT_PROJECT_NAME} PUBLIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/imgui_impl_renderer.cpp
)

#target_sources(${PARENT_PROJECT_NAME}
#        PUBLIC
#
#)

#set_target_properties(${PROJECT_NAME} PROPERTIES
#        C_STANDARD 11
#        C_STANDARD_REQUIRED YES
#        C_EXTENSIONS ON
#        CXX_STANDARD 17
#        CXX_STANDARD_REQUIRED 17
#        CXX_EXTENSIONS ON
#)

#target_include_directories(${PROJECT_NAME}
#        SYSTEM
#        PUBLIC
#        ${imgui_SOURCE_DIR}/
#)

target_include_directories(${PARENT_PROJECT_NAME}
        SYSTEM
        PUBLIC
        ${imgui_SOURCE_DIR}/
        ${CMAKE_CURRENT_SOURCE_DIR}/
)
