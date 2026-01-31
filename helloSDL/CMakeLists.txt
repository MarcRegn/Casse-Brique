cmake_minimum_required(VERSION 4.0)
project(helloSDL C)

set(CMAKE_C_STANDARD 17)


set(SDL2_PATH "C:\\Program Files\\SDL2-2.32.8\\x86_64-w64-mingw32")
set(SDL2_TTF_PATH "C:\\Program Files\\SDL2_ttf-2.24.0\\x86_64-w64-mingw32")
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)


include_directories( ${SDL2_INCLUDE_DIR} )
include_directories( ${SDL2_TTF_INCLUDE_DIRS})

add_executable(helloSDL main.c
        cmake-build-debug/fonct.c
        cmake-build-debug/fonct.h)

target_link_libraries(helloSDL ${SDL2_LIBRARY} ${SDL2_TTF_LIBRARIES})
