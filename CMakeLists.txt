cmake_minimum_required(VERSION 3.28)

set(CMAKE_OSX_DEPLOYMENT_TARGET 11.0 CACHE STRING "Oldest macOS that can run the game")
project(TicTacToe VERSION 1.1 LANGUAGES C)
set(APP_ID io.github.raedaddala.tictactoe)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>") # no VCRUNTIME140.dll needed

option(WARNINGS_AS_ERRORS "Stop the build on a warning in the game's own code" OFF)
option(SANITIZE_UNDEFINED "Stop the game on undefined behaviour in its own code (GCC or Clang)" OFF)

# Static dependencies: the game is a single executable.
set(BUILD_SHARED_LIBS OFF)
foreach(unused CAMERA DIALOG GPU HAPTIC HIDAPI JOYSTICK POWER SENSOR TRAY X11_XTEST)
    set(SDL_${unused} OFF)
endforeach()
set(SDLTTF_VENDORED ON) # build SDL_ttf's own FreeType
set(SDLTTF_HARFBUZZ OFF)
set(SDLTTF_PLUTOSVG OFF)

include(FetchContent)
FetchContent_Declare(SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
    URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
    SYSTEM EXCLUDE_FROM_ALL)
FetchContent_Declare(SDL3_ttf # from git: its archives leave out FreeType
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG a1ce3670aec736ecbf0936c43f2f0cc53aa61e5b # 3.2.2
    GIT_SUBMODULES external/freetype
    GIT_SUBMODULES_RECURSE OFF
    SYSTEM EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL3 SDL3_ttf)

file(GLOB_RECURSE sources CONFIGURE_DEPENDS src/*.c)
add_executable(TicTacToe WIN32 MACOSX_BUNDLE ${sources})
target_include_directories(TicTacToe PRIVATE src)
target_compile_definitions(TicTacToe PRIVATE APP_ID="${APP_ID}" APP_VERSION="${PROJECT_VERSION}")
target_link_libraries(TicTacToe PRIVATE SDL3::SDL3-static SDL3_ttf::SDL3_ttf-static)
set_target_properties(TicTacToe PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
    COMPILE_WARNING_AS_ERROR ${WARNINGS_AS_ERRORS})

# Compiles a file into the executable as a byte array.
function(embed source name file)
    file(READ ${file} bytes HEX)
    string(REGEX REPLACE "(..)" "0x\\1,\n" bytes "${bytes}")
    file(CONFIGURE OUTPUT ${source} @ONLY CONTENT
        "const unsigned char ${name}_DATA[] = {\n${bytes}};\nconst unsigned int ${name}_SIZE = sizeof ${name}_DATA;\n")
    target_sources(TicTacToe PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/${source})
endfunction()
embed(Font.c FONT assets/Oxanium.ttf)
foreach(sound X O WIN DRAW)
    string(TOLOWER ${sound} file)
    embed(Sound${sound}.c SOUND_${sound} assets/sounds/${file}.wav)
endforeach()
if(LINUX)
    embed(Icon.c ICON assets/icon.png)
elseif(WIN32)
    enable_language(RC)
    configure_file(packaging/windows.rc.in windows.rc @ONLY)
    target_sources(TicTacToe PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/windows.rc)
endif()

if(MSVC)
    target_compile_options(TicTacToe PRIVATE /W4)
else()
    target_compile_options(TicTacToe PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wdouble-promotion
        -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes -Wundef -Wcast-qual -Wvla)
endif()
if(SANITIZE_UNDEFINED)
    target_compile_options(TicTacToe PRIVATE -fsanitize=undefined -fno-sanitize-recover=all)
    target_link_options(TicTacToe PRIVATE -fsanitize=undefined)
endif()

include(packaging/package.cmake)
