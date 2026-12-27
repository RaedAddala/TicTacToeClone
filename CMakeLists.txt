cmake_minimum_required(VERSION 3.25)

project(TicTacToe VERSION 1.0 LANGUAGES C)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>") # no VCRUNTIME140.dll needed

option(WARNINGS_AS_ERRORS "Stop the build on a warning in the game's own code" OFF)
option(SANITIZE_UNDEFINED "Stop the game on undefined behaviour in its own code (GCC or Clang)" OFF)

# Static dependencies: the game is a single executable.
set(BUILD_SHARED_LIBS OFF)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL2TTF_VENDORED ON) # build the FreeType that ships with SDL2_ttf
set(CMAKE_POLICY_VERSION_MINIMUM 3.5) # that FreeType asks for CMake 3.0, which CMake 4 refuses

include(FetchContent)
FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
    URL_HASH SHA256=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165
    SYSTEM OVERRIDE_FIND_PACKAGE) # SDL2_ttf's find_package(SDL2) gets this one
FetchContent_Declare(SDL2_ttf
    URL https://github.com/libsdl-org/SDL_ttf/releases/download/release-2.24.0/SDL2_ttf-2.24.0.tar.gz
    URL_HASH SHA256=0b2bf1e7b6568adbdbc9bb924643f79d9dedafe061fa1ed687d1d9ac4e453bfd
    SYSTEM)
FetchContent_MakeAvailable(SDL2 SDL2_ttf)

# The font is compiled into the executable as a byte array.
file(READ assets/Oxanium.ttf font HEX)
string(REGEX REPLACE "(..)" "0x\\1,\n" font "${font}")
file(CONFIGURE OUTPUT Font.c @ONLY
    CONTENT "const unsigned char FONT_DATA[] = {\n${font}};\nconst unsigned int FONT_SIZE = sizeof FONT_DATA;\n")

file(GLOB_RECURSE sources CONFIGURE_DEPENDS src/*.c)
add_executable(TicTacToe WIN32 ${sources} ${CMAKE_CURRENT_BINARY_DIR}/Font.c)
target_include_directories(TicTacToe PRIVATE src)
target_link_libraries(TicTacToe PRIVATE SDL2::SDL2main SDL2::SDL2-static SDL2_ttf::SDL2_ttf-static)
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
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT TicTacToe)

install(TARGETS TicTacToe)
install(FILES LICENSE DESTINATION share/licenses/TicTacToe)
install(FILES assets/OFL.txt DESTINATION share/licenses/TicTacToe RENAME Oxanium-OFL.txt)
set(CPACK_GENERATOR ZIP)
include(CPack)
