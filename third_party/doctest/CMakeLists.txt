project(doctest)
include(FetchContent)
find_package(Git REQUIRED)

FetchContent_Declare( ${PROJECT_NAME}
        GIT_REPOSITORY https://github.com/doctest/doctest
        GIT_TAG v2.4.12
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(${PROJECT_NAME})
FetchContent_GetProperties(${PROJECT_NAME})
set(DOCTEST_INCLUDE_DIR ${doctest_INCLUDE_DIRS}/ CACHE INTERNAL "Path to include folder for seecs")

#set(DOCTEST_INCLUDE_DIR ${source_dir}/ CACHE INTERNAL "Path to include folder for doctest")
