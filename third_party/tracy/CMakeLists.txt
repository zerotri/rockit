project(tracy)
include(ExternalProject)
include(FetchContent)

FetchContent_Declare( tracy
    GIT_REPOSITORY https://github.com/wolfpld/tracy.git
    GIT_TAG 37aff70
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(tracy)
target_compile_definitions(TracyClient PUBLIC TRACY_FIBERS)

set(TRACY_INCLUDE_DIRS "${TRACY_INCLUDE_DIRS}" PARENT_SCOPE)
set(TRACY_LIBRARY_DIRS "${TRACY_LIBRARY_DIRS}" PARENT_SCOPE)
set(TRACY_LIBRARIES "${TRACY_LIBRARIES}" PARENT_SCOPE)
