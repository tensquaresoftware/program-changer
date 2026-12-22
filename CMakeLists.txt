# JUCE audio plugin project (CMake). Do not remove cmake_minimum_required / project() order.
cmake_minimum_required(VERSION 3.22)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(APPLE)
    execute_process(COMMAND uname -m OUTPUT_VARIABLE HOST_ARCH OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT CMAKE_OSX_ARCHITECTURES)
        set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "Build architectures for macOS (arm64 or x86_64)")
    endif()
    if(HOST_ARCH STREQUAL "arm64")
        if(CMAKE_BINARY_DIR MATCHES "Builds/macOS/Intel/")
            message(FATAL_ERROR
                "On Apple Silicon, do not use the macOS Intel presets (macos-debug-x86_64 / macos-release-x86_64; meant for native Mac Intel). Use macos-debug-arm64 / macos-release-arm64, or a Universal preset. To list all presets: cmake --list-presets.")
        endif()
    elseif(HOST_ARCH STREQUAL "x86_64" OR HOST_ARCH STREQUAL "i386")
        if(CMAKE_BINARY_DIR MATCHES "Builds/macOS/ARM/")
            message(FATAL_ERROR
                "On Mac Intel, do not use the macOS Apple Silicon presets (macos-debug-arm64 / macos-release-arm64). Use macos-debug-x86_64 instead. To list all presets: cmake --list-presets.")
        endif()
    endif()
    if(NOT CMAKE_GENERATOR)
        find_program(NINJA_EXE ninja)
        if(NINJA_EXE)
            set(CMAKE_GENERATOR "Ninja" CACHE INTERNAL "")
        endif()
    endif()
elseif(WIN32)
    if(NOT CMAKE_GENERATOR)
        set(CMAKE_GENERATOR "Visual Studio 18 2026" CACHE INTERNAL "")
    endif()
endif()

project(Program-Changer VERSION 1.0.0)

option(USER_COPY_TO_SYSTEM_FOLDERS "Copy plugins to system folders after build" OFF)
option(USER_COPY_TO_ARTEFACTS_DIR "Copy build outputs to ARTEFACTS_DIR after build" OFF)
set(ARTEFACTS_DIR "" CACHE PATH "Central artefacts destination used only when USER_COPY_TO_ARTEFACTS_DIR=ON")

if(USER_COPY_TO_ARTEFACTS_DIR AND ARTEFACTS_DIR STREQUAL "")
    message(FATAL_ERROR "USER_COPY_TO_ARTEFACTS_DIR is ON but ARTEFACTS_DIR is empty.")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(JUCE_DIR "" CACHE PATH "Path to JUCE installation")
if(JUCE_DIR STREQUAL "" AND DEFINED ENV{JUCE_DIR} AND NOT "$ENV{JUCE_DIR}" STREQUAL "")
    set(JUCE_DIR "$ENV{JUCE_DIR}" CACHE PATH "Path to JUCE installation" FORCE)
endif()
if(JUCE_DIR STREQUAL "" OR NOT EXISTS "${JUCE_DIR}")
    if(APPLE AND EXISTS "/Applications/JUCE")
        set(JUCE_DIR "/Applications/JUCE" CACHE PATH "Path to JUCE installation" FORCE)
    elseif(WIN32 AND EXISTS "C:/Program Files/JUCE")
        set(JUCE_DIR "C:/Program Files/JUCE" CACHE PATH "Path to JUCE installation" FORCE)
    elseif(UNIX AND NOT APPLE AND EXISTS "/usr/local/JUCE")
        set(JUCE_DIR "/usr/local/JUCE" CACHE PATH "Path to JUCE installation" FORCE)
    endif()
endif()
if(JUCE_DIR STREQUAL "" OR NOT EXISTS "${JUCE_DIR}")
    message(FATAL_ERROR "JUCE not found. Set JUCE_DIR (environment or -DJUCE_DIR) or install JUCE in a standard location.")
endif()

add_subdirectory("${JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE")

set(PLUGIN_SOURCES
    Source/ProgramNumber.cpp
    Source/MidiChannel.cpp
    Source/HostPrograms.cpp
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

set(PLUGIN_FORMATS_LIST AU VST3 Standalone)
if(NOT APPLE)
    list(REMOVE_ITEM PLUGIN_FORMATS_LIST AU)
endif()

if(WIN32)
    set(COPY_PLUGIN_AFTER_BUILD_VALUE FALSE)
else()
    set(COPY_PLUGIN_AFTER_BUILD_VALUE ${USER_COPY_TO_SYSTEM_FOLDERS})
endif()

juce_add_plugin(Program-Changer
    COMPANY_NAME "Ten Square Software"
    COMPANY_COPYRIGHT "2026 © Ten Square Software"
    COMPANY_WEBSITE "https://github.com/tensquaresoftware/luthier"
    COMPANY_EMAIL "tensquaresoftware@gmail.com"
    BUNDLE_ID "com.TenSquareSoftware.Program-Changer"
    PLUGIN_MANUFACTURER_CODE "Tssf"
    PLUGIN_CODE "Iz7j"
    FORMATS ${PLUGIN_FORMATS_LIST}
    PRODUCT_NAME "Program-Changer"
    PLUGIN_NAME "Program Changer"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    DESCRIPTION ""
    VST_NUM_MIDI_INS 16
    VST_NUM_MIDI_OUTS 16
    COPY_PLUGIN_AFTER_BUILD ${COPY_PLUGIN_AFTER_BUILD_VALUE}
    VST3_CATEGORIES "Fx"
    AU_MAIN_TYPE "kAudioUnitType_Effect"
)

target_sources(Program-Changer PRIVATE ${PLUGIN_SOURCES})
target_include_directories(Program-Changer PRIVATE Source)

target_link_libraries(Program-Changer
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

target_compile_definitions(Program-Changer
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_REPORT_APP_USAGE=0
)

if(USER_COPY_TO_ARTEFACTS_DIR)
    if(APPLE)
        set(ARCH_LIST ${CMAKE_OSX_ARCHITECTURES})
        list(FIND ARCH_LIST "arm64" IDX_ARM64)
        list(FIND ARCH_LIST "x86_64" IDX_X86_64)
        if(NOT IDX_ARM64 EQUAL -1 AND NOT IDX_X86_64 EQUAL -1)
            set(PLUGIN_ARCH_SUBFOLDER "Universal")
        elseif(NOT IDX_ARM64 EQUAL -1)
            set(PLUGIN_ARCH_SUBFOLDER "ARM")
        elseif(NOT IDX_X86_64 EQUAL -1)
            if(HOST_ARCH STREQUAL "arm64")
                set(PLUGIN_ARCH_SUBFOLDER "Intel-Rosetta")
            else()
                set(PLUGIN_ARCH_SUBFOLDER "Intel")
            endif()
        else()
            set(PLUGIN_ARCH_SUBFOLDER "ARM")
        endif()
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR}/macOS/${PLUGIN_ARCH_SUBFOLDER}")
    elseif(WIN32)
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR}/Windows")
    else()
        set(ARTEFACTS_DEST "${ARTEFACTS_DIR}/Linux")
    endif()

    set(ALL_PLUGIN_TARGETS)
    set(COPY_COMMANDS)

    if(PLUGIN_FORMATS_LIST MATCHES "VST3")
        list(APPEND ALL_PLUGIN_TARGETS "Program-Changer_VST3")
        set(VST3_SOURCE_DIR "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/VST3/Program-Changer.vst3")
        set(VST3_DEST_DIR "${ARTEFACTS_DEST}/VST3/Program-Changer.vst3")
        list(APPEND COPY_COMMANDS
            COMMAND ${CMAKE_COMMAND} -E echo "Copying VST3 to ${ARTEFACTS_DEST}/VST3/"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/VST3"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${VST3_DEST_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${VST3_SOURCE_DIR}" "${VST3_DEST_DIR}"
        )
    endif()

    if(PLUGIN_FORMATS_LIST MATCHES "Standalone")
        list(APPEND ALL_PLUGIN_TARGETS "Program-Changer_Standalone")
        if(APPLE)
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/Standalone/Program-Changer.app")
            set(STANDALONE_DEST_DIR "${ARTEFACTS_DEST}/Standalone/Program-Changer.app")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E remove_directory "${STANDALONE_DEST_DIR}"
                COMMAND ${CMAKE_COMMAND} -E copy_directory "${STANDALONE_SOURCE}" "${STANDALONE_DEST_DIR}"
            )
        elseif(WIN32)
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/Standalone/Program-Changer.exe")
            set(STANDALONE_DEST "${ARTEFACTS_DEST}/Standalone/Program-Changer.exe")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${STANDALONE_SOURCE}" "${STANDALONE_DEST}"
            )
        else()
            set(STANDALONE_SOURCE "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/Standalone/Program-Changer")
            set(STANDALONE_DEST "${ARTEFACTS_DEST}/Standalone/Program-Changer")
            list(APPEND COPY_COMMANDS
                COMMAND ${CMAKE_COMMAND} -E echo "Copying Standalone to ${ARTEFACTS_DEST}/Standalone/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/Standalone"
                COMMAND ${CMAKE_COMMAND} -E copy "${STANDALONE_SOURCE}" "${STANDALONE_DEST}"
            )
        endif()
    endif()

    if(APPLE AND PLUGIN_FORMATS_LIST MATCHES "AU")
        list(APPEND ALL_PLUGIN_TARGETS "Program-Changer_AU")
        set(AU_SOURCE_DIR "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/AU/Program-Changer.component")
        set(AU_DEST_DIR "${ARTEFACTS_DEST}/AU/Program-Changer.component")
        list(APPEND COPY_COMMANDS
            COMMAND ${CMAKE_COMMAND} -E echo "Copying AU to ${ARTEFACTS_DEST}/AU/"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${ARTEFACTS_DEST}/AU"
            COMMAND ${CMAKE_COMMAND} -E remove_directory "${AU_DEST_DIR}"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${AU_SOURCE_DIR}" "${AU_DEST_DIR}"
        )
    endif()

    add_custom_target(CopyToArtefactsDir ALL
        ${COPY_COMMANDS}
        DEPENDS ${ALL_PLUGIN_TARGETS}
        COMMENT "Copying all plugin artefacts to ${ARTEFACTS_DEST}"
        VERBATIM
    )
endif()

if(WIN32 AND USER_COPY_TO_SYSTEM_FOLDERS AND PLUGIN_FORMATS_LIST MATCHES "VST3")
    set(VST3_SYSTEM_DEST "C:/Program Files/Common Files/VST3")
    set(VST3_ELEVATED_SCRIPT "${CMAKE_SOURCE_DIR}/CMake/CopyVst3Elevated.ps1")
    set(VST3_SOURCE_PATH "${CMAKE_BINARY_DIR}/Program-Changer_artefacts/$<CONFIG>/VST3/Program-Changer.vst3")
    set(VST3_ARGS_FILE "${CMAKE_BINARY_DIR}/vst3_copy_args.txt")
    add_custom_target(CopyVST3ToSystemFolder ALL
        COMMAND ${CMAKE_COMMAND} -E echo "Copying VST3 to ${VST3_SYSTEM_DEST} (UAC may prompt for admin rights)..."
        COMMAND PowerShell -NoProfile -ExecutionPolicy Bypass -Command "Set-Content -LiteralPath '${VST3_ARGS_FILE}' -Value '${VST3_SOURCE_PATH}','${VST3_SYSTEM_DEST}' -Encoding UTF8"
        COMMAND PowerShell -NoProfile -ExecutionPolicy Bypass -Command "Start-Process PowerShell -Verb RunAs -Wait -ArgumentList '-NoProfile','-ExecutionPolicy','Bypass','-File','${VST3_ELEVATED_SCRIPT}','-ArgsFile','${VST3_ARGS_FILE}'; exit 0"
        DEPENDS Program-Changer_VST3
        COMMENT "Copying VST3 to ${VST3_SYSTEM_DEST} (elevated)"
        VERBATIM
    )
endif()

option(PROGRAM_CHANGER_BUILD_TESTS "Build Core unit tests" ON)
if(PROGRAM_CHANGER_BUILD_TESTS)
    enable_testing()
    set(PROGRAM_CHANGER_CORE_SOURCES
        Source/ProgramNumber.cpp
        Source/MidiChannel.cpp
        Source/HostPrograms.cpp
    )
    set(PROGRAM_CHANGER_CORE_TEST_SOURCES
        Tests/TestMain.cpp
        Tests/TestProgramNumber.cpp
        Tests/TestProgramChangeRequest.cpp
        Tests/TestHostPrograms.cpp
        Tests/TestProgramControl.cpp
        Tests/TestMidiChannel.cpp
        Tests/TestMidiChannelControl.cpp
        Tests/TestMidiOutputControl.cpp
    )
    add_executable(Program-ChangerTests
        ${PROGRAM_CHANGER_CORE_TEST_SOURCES}
        ${PROGRAM_CHANGER_CORE_SOURCES}
    )
    target_include_directories(Program-ChangerTests PRIVATE Source)
    target_compile_features(Program-ChangerTests PRIVATE cxx_std_23)
    add_test(NAME Program-ChangerTests COMMAND Program-ChangerTests)
endif()
