cmake_minimum_required(VERSION 3.20)
project(Tetris CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Path to your downloaded raylib web build
set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/raylib-wasm")
add_executable(tetris src/main.cpp
        src/grid.cpp
        src/grid.h
        src/block.h
        src/position.h
        src/position.cpp
        src/colors.h
        src/colors.cpp
        src/block.cpp
        src/blocks.cpp
        src/game.cpp
        src/game.h
)
target_include_directories(tetris PRIVATE "${RAYLIB_DIR}/include" src)
target_link_libraries(tetris PRIVATE "${RAYLIB_DIR}/lib/libraylib.a")
if (EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    target_compile_options(tetris PRIVATE -Os -Wall -Wextra)
    target_link_options(tetris PRIVATE
            "-sUSE_GLFW=3"
            "-sASYNCIFY"
            "-sWASM=1"
            "-sGL_ENABLE_GET_PROC_ADDRESS=1"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sASSERTIONS=1"
           # "--preload-file=${CMAKE_SOURCE_DIR}/assets@assets"
           # "--shell-file=${CMAKE_SOURCE_DIR}/web/shell.html"
    )
    #set_property(TARGET tetris APPEND PROPERTY LINK_DEPENDS "${CMAKE_SOURCE_DIR}/web/shell.html")
endif()