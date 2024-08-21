project(imgui)
include(ExternalProject)
find_package(Git REQUIRED)
include(FetchContent)

FetchContent_Populate(${PROJECT_NAME}
        GIT_REPOSITORY "https://github.com/ocornut/imgui"
        GIT_TAG "master" )

add_library(${PROJECT_NAME} STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)

set_target_properties(${PROJECT_NAME} PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
        C_EXTENSIONS ON
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED 17
        CXX_EXTENSIONS ON
)

target_include_directories(${PROJECT_NAME}
        SYSTEM
        PUBLIC
        ${imgui_SOURCE_DIR}/imgui/
)

set(IMGUI_INCLUDE_DIR ${DOWNLOAD_DIR}/ CACHE INTERNAL "Path to include folder for imgui")
