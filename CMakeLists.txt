cmake_minimum_required(VERSION 3.28)

project(TicTacToe VERSION 1.0 LANGUAGES C)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>") # no VCRUNTIME140.dll needed

option(WARNINGS_AS_ERRORS "Stop the build on a warning in the game's own code" OFF)
option(SANITIZE_UNDEFINED "Stop the game on undefined behaviour in its own code (GCC or Clang)" OFF)

# Static dependencies: the game is a single executable.
set(BUILD_SHARED_LIBS OFF)
foreach(unused AUDIO CAMERA DIALOG GPU HAPTIC HIDAPI JOYSTICK POWER SENSOR TRAY X11_XTEST)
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

# The font is compiled into the executable as a byte array.
file(READ assets/Oxanium.ttf font HEX)
string(REGEX REPLACE "(..)" "0x\\1,\n" font "${font}")
file(CONFIGURE OUTPUT Font.c @ONLY
    CONTENT "const unsigned char FONT_DATA[] = {\n${font}};\nconst unsigned int FONT_SIZE = sizeof FONT_DATA;\n")

file(GLOB_RECURSE sources CONFIGURE_DEPENDS src/*.c)
add_executable(TicTacToe WIN32 ${sources} ${CMAKE_CURRENT_BINARY_DIR}/Font.c)
target_include_directories(TicTacToe PRIVATE src)
target_link_libraries(TicTacToe PRIVATE SDL3::SDL3-static SDL3_ttf::SDL3_ttf-static)
set_target_properties(TicTacToe PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
    COMPILE_WARNING_AS_ERROR ${WARNINGS_AS_ERRORS})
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

install(TARGETS TicTacToe)
install(FILES LICENSE DESTINATION share/licenses/TicTacToe)
install(FILES assets/OFL.txt DESTINATION share/licenses/TicTacToe RENAME Oxanium-OFL.txt)
install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION share/licenses/TicTacToe RENAME SDL3.txt)
install(FILES ${sdl3_ttf_SOURCE_DIR}/external/freetype/docs/FTL.TXT DESTINATION share/licenses/TicTacToe
    RENAME FreeType-FTL.txt)
install(FILES README.md DESTINATION share/doc/TicTacToe) # holds the credit FreeType asks for
set(CPACK_GENERATOR ZIP)
include(CPack)
