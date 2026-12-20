cmake_minimum_required(VERSION 3.20)

project(mmx4_pc C)

if(NOT CMAKE_SYSTEM_NAME MATCHES "Linux|Darwin|Windows")
    message(FATAL_ERROR "The MMX4 PC build supports Linux, macOS and Windows")
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tools/psyz/psyz/CMakeLists.txt")
    message(FATAL_ERROR
        "Psy-Z is missing; run: git submodule update --init tools/psyz")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(MMX4_PC_ASAN "Trap accesses to placeholder game data" ON)
option(MMX4_PC_COVERAGE "Collect LLVM source coverage during movie checks" OFF)
if(MMX4_PC_COVERAGE AND NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "MMX4_PC_COVERAGE requires Clang and matching LLVM coverage tools")
endif()
set(MMX4_PC_VERSION "us" CACHE STRING "Game version to build: us, jp or eu")
set_property(CACHE MMX4_PC_VERSION PROPERTY STRINGS us jp eu)
if(NOT MMX4_PC_VERSION MATCHES "^(us|jp|eu)$")
    message(FATAL_ERROR "MMX4_PC_VERSION must be us, jp or eu, got ${MMX4_PC_VERSION}")
endif()
string(TOUPPER "${MMX4_PC_VERSION}" MMX4_PC_VERSION_UPPER)
option(MMX4_PC_EDITOR "Build the stage editor (interface needs the sdl3_gpu renderer)" OFF)
if(MMX4_PC_EDITOR)
    enable_language(CXX)
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

add_subdirectory(tools/psyz/psyz tools/psyz-build)
if(MMX4_PC_EDITOR AND NOT PSYZ_RENDERER STREQUAL "sdl3_gpu")
    message(STATUS "MMX4_PC_EDITOR without sdl3_gpu: data layer and script driver only")
endif()

file(GLOB MMX4_PC_GAME_SOURCES CONFIGURE_DEPENDS
    src/main/*.c
    src/main/data/*.c
    src/main/effects/*.c
    src/main/items/*.c
    src/main/layers/*.c
    src/main/mains/*.c
    src/main/misc/*.c
    src/main/quads/*.c
    src/main/shots/*.c
    src/main/unks/*.c
    src/main/visuals/*.c
    src/main/weapons/*.c
)

add_library(mmx4_game OBJECT
    src/pc/bg_tile_cache.c
    src/pc/debug_menu.c
    src/pc/file_dialog.c
    src/pc/input.c
    src/pc/keymap.c
    src/pc/loading.c
    src/pc/memcard.c
    src/pc/objectlog.c
    src/pc/options_menu.c
    src/pc/oracle.c
    src/pc/placeholder.c
    src/pc/renderlog.c
    src/pc/saturn_heat.c
    src/pc/saturn_music.c
    src/pc/scratchpad.c
    src/pc/screenshot.c
    src/pc/stubs.c
    src/pc/threads.c
    src/pc/weapon_order.c
    ${MMX4_PC_GAME_SOURCES}
)
if(WIN32)
    target_sources(mmx4_game PRIVATE src/pc/fibers_win32.c src/pc/playerdump_win32.c)
else()
    target_sources(mmx4_game PRIVATE src/pc/playerdump.c)
endif()
target_compile_definitions(mmx4_game PUBLIC MMX4_PC=1 __psyz=1
    VERSION_${MMX4_PC_VERSION_UPPER}=1)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(mmx4_game PUBLIC
        -ffunction-sections -fdata-sections
        -fno-strict-aliasing
        -Werror=implicit-function-declaration)
endif()
if(MSVC)
    target_compile_definitions(mmx4_game PUBLIC _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(mmx4_game PUBLIC
        -Wno-error=int-conversion
        -Wno-error=incompatible-function-pointer-types)
endif()
target_include_directories(mmx4_game PUBLIC include tools/psyz/psyz/include)
target_link_libraries(mmx4_game PUBLIC psyz)
if(NOT WIN32)
    target_link_libraries(mmx4_game PUBLIC z)
endif()
if(MMX4_PC_COVERAGE)
    target_compile_options(mmx4_game PUBLIC -fprofile-instr-generate -fcoverage-mapping)
    target_link_options(mmx4_game PUBLIC -fprofile-instr-generate)
endif()
if(MMX4_PC_EDITOR)
    target_sources(mmx4_game PRIVATE
        src/pc/editor_controller.c
        src/pc/editor_data.c
        src/pc/editor_document.c
        src/pc/editor_iso.c
        src/pc/editor_palette.c
        src/pc/editor_pick.c
        src/pc/editor_script.c
        src/pc/editor_sprite.c
        src/pc/editor_screen.c)
    if(PSYZ_RENDERER STREQUAL "sdl3_gpu")
        set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/tools/psyz/external/cimgui/imgui)
        target_sources(mmx4_game PRIVATE
            src/pc/editor.cpp
            ${IMGUI_DIR}/imgui.cpp
            ${IMGUI_DIR}/imgui_draw.cpp
            ${IMGUI_DIR}/imgui_tables.cpp
            ${IMGUI_DIR}/imgui_widgets.cpp
            ${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp
            ${IMGUI_DIR}/backends/imgui_impl_sdlgpu3.cpp)
        target_include_directories(mmx4_game PRIVATE ${IMGUI_DIR} ${IMGUI_DIR}/backends)
    else()
        target_sources(mmx4_game PRIVATE src/pc/editor_headless.c)
    endif()
    target_compile_definitions(mmx4_game PUBLIC MMX4_PC_EDITOR=1)
endif()
if(APPLE)
    target_link_options(mmx4_game PUBLIC -Wl,-dead_strip)
elseif(MSVC)
    target_link_options(mmx4_game PUBLIC /OPT:REF)
else()
    target_link_options(mmx4_game PUBLIC -Wl,--gc-sections)
endif()
if(MMX4_PC_ASAN AND CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_definitions(mmx4_game PUBLIC MMX4_PC_ASAN=1)
    target_compile_options(mmx4_game PUBLIC
        -fsanitize=address
        -fno-omit-frame-pointer)
    target_link_options(mmx4_game PUBLIC -fsanitize=address)
endif()

add_executable(mmx4_pc src/pc/main.c)
target_link_libraries(mmx4_pc PRIVATE mmx4_game)

psyz_title(mmx4_pc "Mega Man X4")

include(CTest)
if(BUILD_TESTING)
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    add_test(
        NAME pc_scene_suite
        COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/oracle/run_pc_scene_suite.py"
            --binary "$<TARGET_FILE:mmx4_pc>"
            --output "${CMAKE_CURRENT_BINARY_DIR}/pc-object-changes"
    )

    if(MMX4_PC_VERSION STREQUAL "us")
        file(GLOB_RECURSE MMX4_TEST_SOURCES CONFIGURE_DEPENDS tests/main/*.c tests/integration/*.c)
        set(MMX4_TEST_REGISTRY "#include \"test_runtime.h\"\n")
        set(MMX4_TEST_SUITES "")
        foreach(source IN LISTS MMX4_TEST_SOURCES)
            file(RELATIVE_PATH suite "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${source}")
            string(REGEX REPLACE "\\.c$" "" suite "${suite}")
            string(MAKE_C_IDENTIFIER "suite_${suite}" symbol)
            set_source_files_properties("${source}" PROPERTIES COMPILE_DEFINITIONS
                "c_test_groups=${symbol}_groups;c_test_group_count=${symbol}_group_count;c_test_count=${symbol}_count")
            string(APPEND MMX4_TEST_REGISTRY
                "extern const struct CTestGroup ${symbol}_groups[];\nextern const u32 ${symbol}_group_count;\n")
            string(APPEND MMX4_TEST_SUITES "    { \"${suite}\", ${symbol}_groups, &${symbol}_group_count },\n")
        endforeach()
        string(APPEND MMX4_TEST_REGISTRY
            "struct CTestSuite { const char* name; const struct CTestGroup* groups; const u32* group_count; };\n"
            "const struct CTestSuite c_test_suites[] = {\n${MMX4_TEST_SUITES}};\n"
            "const u32 c_test_suite_count = COUNT(c_test_suites);\n")
        file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/test_registry.c" CONTENT "${MMX4_TEST_REGISTRY}")

        add_library(mmx4_test_application_globals OBJECT src/pc/main.c)
        target_compile_definitions(mmx4_test_application_globals PRIVATE
            main=mmx4_pc_application_main)
        target_link_libraries(mmx4_test_application_globals PRIVATE mmx4_game)

        add_executable(mmx4_tests
            tests/runtime/runner.c
            tests/runtime/test_runtime.c
            "${CMAKE_CURRENT_BINARY_DIR}/test_registry.c"
            $<TARGET_OBJECTS:mmx4_test_application_globals>
            ${MMX4_TEST_SOURCES}
        )
        target_include_directories(mmx4_tests PRIVATE tests tests/runtime)
        if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(mmx4_tests PRIVATE -UNDEBUG)
        elseif(MSVC)
            target_compile_options(mmx4_tests PRIVATE /UNDEBUG /FIposix_env.h)
            target_include_directories(mmx4_tests PRIVATE tests/compat/msvc)
        endif()
        target_link_libraries(mmx4_tests PRIVATE mmx4_game)
        add_test(NAME unit_tests COMMAND mmx4_tests)
    endif()
    add_executable(pc_keymap_test tests/pc_keymap_test.c src/pc/keymap.c)
    target_include_directories(pc_keymap_test PRIVATE include tools/psyz/psyz/include)
    target_link_libraries(pc_keymap_test PRIVATE SDL3::SDL3)
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(pc_keymap_test PRIVATE -UNDEBUG)
    elseif(MSVC)
        target_compile_options(pc_keymap_test PRIVATE /UNDEBUG)
    endif()
    add_test(NAME pc_keymap COMMAND pc_keymap_test)
    add_executable(editor_document_test
        tests/editor_document_test.c src/pc/editor_document.c
        src/pc/editor_palette.c)
    target_include_directories(editor_document_test PRIVATE src/pc)
    add_test(NAME editor_document COMMAND editor_document_test)
    add_executable(editor_palette_test
        tests/editor_palette_test.c src/pc/editor_palette.c)
    target_include_directories(editor_palette_test PRIVATE src/pc)
    add_test(NAME editor_palette COMMAND editor_palette_test)
    add_executable(editor_iso_test tests/editor_iso_test.c src/pc/editor_iso.c)
    target_include_directories(editor_iso_test PRIVATE src/pc)
    add_test(NAME editor_iso COMMAND editor_iso_test)
    add_executable(editor_pick_test tests/editor_pick_test.c src/pc/editor_pick.c)
    target_include_directories(editor_pick_test PRIVATE src/pc)
    add_test(NAME editor_pick COMMAND editor_pick_test)
    add_test(NAME editor_palette_patch
        COMMAND "${Python3_EXECUTABLE}" -I
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_palette_patch_test.py")
    add_executable(editor_controller_test
        tests/editor_controller_test.c src/pc/editor_controller.c
        src/pc/editor_document.c src/pc/editor_palette.c)
    target_include_directories(editor_controller_test PRIVATE src/pc)
    add_test(NAME editor_controller COMMAND editor_controller_test)
    add_executable(editor_sprite_test
        tests/editor_sprite_test.c src/pc/editor_sprite.c)
    target_include_directories(editor_sprite_test PRIVATE src/pc)
    add_test(NAME editor_sprite COMMAND editor_sprite_test)
    add_executable(editor_screen_test
        tests/editor_screen_test.c src/pc/editor_screen.c)
    target_include_directories(editor_screen_test PRIVATE src/pc)
    add_test(NAME editor_screen COMMAND editor_screen_test)
    set(MMX4_PALETTE_SCRIPT_WRAPPER "")
    if(PSYZ_RENDERER STREQUAL "sdl3_gpu")
        find_program(XVFB_RUN_EXECUTABLE xvfb-run)
        if(XVFB_RUN_EXECUTABLE)
            set(MMX4_PALETTE_SCRIPT_WRAPPER
                "${XVFB_RUN_EXECUTABLE}" -a -s "-screen 0 1280x960x24")
        endif()
    endif()
    if(MMX4_PC_EDITOR AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue" AND
       (NOT PSYZ_RENDERER STREQUAL "sdl3_gpu" OR MMX4_PALETTE_SCRIPT_WRAPPER))
        add_test(NAME editor_palette_script
            COMMAND ${MMX4_PALETTE_SCRIPT_WRAPPER} "${Python3_EXECUTABLE}" -I
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_palette_script_test.py"
                --binary "$<TARGET_FILE:mmx4_pc>"
                --cue "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
        set_tests_properties(editor_palette_script PROPERTIES TIMEOUT 300)
        add_test(NAME editor_palette_effects
            COMMAND ${MMX4_PALETTE_SCRIPT_WRAPPER} "${Python3_EXECUTABLE}" -I
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_palette_effects_test.py"
                --binary "$<TARGET_FILE:mmx4_pc>"
                --cue "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
        set_tests_properties(editor_palette_effects PROPERTIES TIMEOUT 300)
        add_test(NAME editor_palette_dialogue
            COMMAND ${MMX4_PALETTE_SCRIPT_WRAPPER} "${Python3_EXECUTABLE}" -I
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_palette_dialogue_test.py"
                --binary "$<TARGET_FILE:mmx4_pc>"
                --cue "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
        set_tests_properties(editor_palette_dialogue PROPERTIES TIMEOUT 900 LABELS slow)
    endif()
    find_program(XWD_EXECUTABLE xwd)
    find_program(IMAGEMAGICK_COMPARE compare)
    if(MMX4_PC_EDITOR AND PSYZ_RENDERER STREQUAL "sdl3_gpu" AND
       EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue" AND
       MMX4_PALETTE_SCRIPT_WRAPPER AND XWD_EXECUTABLE AND IMAGEMAGICK_COMPARE)
        add_test(NAME editor_palette_window
            COMMAND ${MMX4_PALETTE_SCRIPT_WRAPPER} "${Python3_EXECUTABLE}" -I
                "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_palette_window_test.py"
                --binary "$<TARGET_FILE:mmx4_pc>"
                --cue "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
        set_tests_properties(editor_palette_window PROPERTIES TIMEOUT 450)
    endif()
    if(MMX4_PC_EDITOR AND CMAKE_SYSTEM_NAME STREQUAL "Linux" AND
       EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
        find_program(XVFB_RUN_EXECUTABLE xvfb-run)
        if(XVFB_RUN_EXECUTABLE)
            add_test(NAME editor_stage_boot
                COMMAND "${XVFB_RUN_EXECUTABLE}" -a -s "-screen 0 1280x960x24"
                    "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/tests/editor_stage_boot_test.py"
                    --binary "$<TARGET_FILE:mmx4_pc>"
                    --cue "${CMAKE_CURRENT_SOURCE_DIR}/disks/mmx4.us.cue")
            set_tests_properties(editor_stage_boot PROPERTIES TIMEOUT 120)
        endif()
    endif()
endif()
