cmake_minimum_required(VERSION 3.24)

project(TicTacToe VERSION 1.0 LANGUAGES C)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>") # no VCRUNTIME140.dll needed

# Static dependencies: the game is a single executable.
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL2GFX_SHARED OFF)
set(SDL2GFX_STATIC ON)

include(FetchContent)
FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
    URL_HASH SHA256=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165
    OVERRIDE_FIND_PACKAGE) # SDL2_gfx's find_package(SDL2) gets this one
FetchContent_Declare(SDL2_gfx
    GIT_REPOSITORY https://github.com/ferzkopp/SDL2_gfx.git
    GIT_TAG 6521c55319b0db7a28f3e750d64f7927040eaeb9) # v1.1.0
FetchContent_MakeAvailable(SDL2 SDL2_gfx)

add_executable(TicTacToe WIN32 src/Main.c src/Game.c src/Input.c src/Render.c)
target_link_libraries(TicTacToe PRIVATE SDL2::SDL2main SDL2_gfx::SDL2_gfx-static)
set_target_properties(TicTacToe PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(TicTacToe PRIVATE /W4)
else()
    target_compile_options(TicTacToe PRIVATE -Wall -Wextra -Wpedantic)
endif()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT TicTacToe)

install(TARGETS TicTacToe)
set(CPACK_GENERATOR ZIP)
include(CPack)
