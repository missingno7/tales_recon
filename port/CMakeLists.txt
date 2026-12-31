# ducktales: the SDL3 port (docs/sdl3-port.md). The game is the Amiga build's staged
# translation units (tools/game_build.py) translated by tools/port_gen.py into
# build/port-gen (never committed), compiled together with the emulated Amiga below.
# A 32-bit build: the game's records hold 4-byte pointers, as on the 68000.
cmake_minimum_required(VERSION 3.20)

if(NOT DEFINED CMAKE_C_COMPILER)
  set(CMAKE_C_COMPILER "C:/msys64/mingw32/bin/gcc.exe" CACHE FILEPATH "MinGW-w64 i686 gcc")
endif()

project(ducktales_port C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)

set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(PORT_GEN_DIR "${REPO_ROOT}/build/port-gen")
set(SDL3_ROOT "C:/tools/sdl3-3.4.16-mingw/SDL3-3.4.16/i686-w64-mingw32" CACHE PATH "SDL3 installation (i686)")
set(SDL3_DIR "${SDL3_ROOT}/lib/cmake/SDL3" CACHE PATH "SDL3 package")

find_package(Python3 COMPONENTS Interpreter REQUIRED)
find_package(SDL3 CONFIG REQUIRED)

# ---- the game: translated at configure time from the staged Amiga build ----
# The generator parses the game's C to keep its 16-bit int (tools/aztec_int.py).
execute_process(COMMAND "${Python3_EXECUTABLE}" -c "import pycparser" RESULT_VARIABLE PYCPARSER_MISSING ERROR_QUIET)
if(PYCPARSER_MISSING)
  message(FATAL_ERROR "${Python3_EXECUTABLE} has no pycparser: install it, or name a Python that has it with -DPython3_EXECUTABLE=")
endif()
execute_process(
  COMMAND "${Python3_EXECUTABLE}" -B "${REPO_ROOT}/tools/port_gen.py"
          --source "${REPO_ROOT}/build/game" --output "${PORT_GEN_DIR}"
          --override-dir "${CMAKE_CURRENT_SOURCE_DIR}/override" --cpp "${CMAKE_C_COMPILER}"
  RESULT_VARIABLE PORT_GEN_RESULT)
if(NOT PORT_GEN_RESULT EQUAL 0)
  message(FATAL_ERROR "tools/port_gen.py failed (run tools/game_build.py --build first)")
endif()
file(GLOB GAME_SOURCES "${PORT_GEN_DIR}/*.c")
set(GAME_ASM "${PORT_GEN_DIR}/asm_symbols.s")
# Aztec C semantics: 16-bit int made explicit by the generator, wrapping arithmetic;
# -O0 because the game busy-waits on globals its interrupt servers change.
set_source_files_properties(${GAME_SOURCES} PROPERTIES
  COMPILE_OPTIONS "-O0;-w;-fpermissive;-fwrapv;-fno-strict-aliasing")
set_source_files_properties(${GAME_ASM} PROPERTIES LANGUAGE C COMPILE_OPTIONS "-x;assembler")

# ---- the emulated Amiga ----
set(PLATFORM_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/run.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/proof.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/guard.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/adf.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/os_exec.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/os_dos.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/os_graphics.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/os_misc.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/runtime.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/asm_ports.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/m68k.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/paula.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/work_time.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/ffp.c")
set_source_files_properties(${PLATFORM_SOURCES} PROPERTIES
  COMPILE_OPTIONS "-O2;-Wall;-fwrapv;-fno-strict-aliasing")

# ---- one run of the game (include/duck_run.h), without a window ----
add_library(duck_run STATIC ${GAME_SOURCES} ${GAME_ASM} ${PLATFORM_SOURCES})
target_include_directories(duck_run PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/include"
                           PRIVATE "${PORT_GEN_DIR}")
target_link_libraries(duck_run PUBLIC -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic)

# ---- a run stops at the first read of initial data that is not recovered (guard.c) ----
option(GUARD_UNRECOVERED_DATA "Report every load of unrecovered initial data" ON)
if(GUARD_UNRECOVERED_DATA)
  target_compile_definitions(duck_run PRIVATE GUARD_UNRECOVERED_DATA)
  set_property(SOURCE ${GAME_SOURCES} ${PLATFORM_SOURCES} APPEND PROPERTY COMPILE_OPTIONS
    "-fsanitize=thread;--param=tsan-instrument-func-entry-exit=0;-fno-builtin")
  set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/guard.c" PROPERTY COMPILE_OPTIONS "-O2;-Wall;-fno-builtin")
  foreach(name memcpy memmove memset strlen strcmp strcpy strncpy strcat strncat)
    target_link_options(duck_run PUBLIC "-Wl,--wrap=${name}")
  endforeach()
endif()

add_executable(ducktales "${CMAKE_CURRENT_SOURCE_DIR}/main.c")
set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/main.c" PROPERTIES COMPILE_OPTIONS "-O2;-Wall")
target_link_libraries(ducktales PRIVATE duck_run SDL3::SDL3)
if(MINGW)
  # A fixed image base: the game stores addresses (DATA hunk, heap arena) in its state, so
  # without address randomization a run's state dumps are byte-identical (docs/sdl3-port.md).
  target_link_options(ducktales PRIVATE -static-libgcc -Wl,--disable-dynamicbase)
endif()
set_target_properties(ducktales PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
add_custom_command(TARGET ducktales POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${SDL3_ROOT}/bin/SDL3.dll" "$<TARGET_FILE_DIR:ducktales>/SDL3.dll"
  VERBATIM)
