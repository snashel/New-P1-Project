
find_package(raylib QUIET)
if(NOT raylib_FOUND)
    include(FetchContent)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
        GIT_TAG "5.5"
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_library(functions
        functions.c
        edmondsJohnson.c
        eulerTour.c
        eulerTour.h
        graphGen.c
        linZhao.c
        dijkstra.c
        visualization.c
)

target_include_directories(functions PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(functions PUBLIC raylib)


if(UNIX)
    target_link_libraries(functions PUBLIC m)
endif()

target_compile_options(functions PRIVATE
    $<$<C_COMPILER_ID:MSVC>:/W4 /utf-8>
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wall -Wextra>
)

add_executable(main main.c)
target_link_libraries(main PRIVATE functions)

