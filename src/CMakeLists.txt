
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

target_include_directories(functions PUBLIC .)

find_package(raylib QUIET)
if (NOT raylib)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
        GIT_TAG "master"
        GIT_PROGRESS TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(main main.c)

target_link_libraries(main functions raylib)

target_link_libraries(functions raylib)

