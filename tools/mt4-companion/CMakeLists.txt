cmake_minimum_required(VERSION 3.20)

# Unitor MT4 Companion — Win32 status + recovery UI (Epic 8.1).
# Ships beside Bridge.exe; never folded into the Bridge target.

set(UNITOR_COMPANION_GEN "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${UNITOR_COMPANION_GEN}")
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/Mt4Companion.manifest.in"
    "${UNITOR_COMPANION_GEN}/Mt4Companion.manifest"
    @ONLY
)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/Mt4Companion.rc.in"
    "${UNITOR_COMPANION_GEN}/Mt4Companion.rc"
    @ONLY
)

add_executable(Mt4Companion WIN32
    CompanionMain.cpp
    CompanionStatus.cpp
    CompanionCopy.cpp
    CompanionPorts.cpp
    CompanionRecovery.cpp
    CompanionWinUtil.cpp
    CompanionBridgeProcess.cpp
    CompanionHiddenChild.cpp
    CompanionMidiEnum.cpp
    CompanionUsbProbe.cpp
    CompanionMidisrv.cpp
    CompanionSnapshot.cpp
    CompanionWin32Host.cpp
    CompanionDialog.cpp
    CompanionDialogLayout.cpp
    CompanionDialogPaint.cpp
    CompanionTray.cpp
    CompanionLogon.cpp
    "${UNITOR_COMPANION_GEN}/Mt4Companion.rc"
    "${UNITOR_COMPANION_GEN}/Mt4Companion.manifest"
)

target_include_directories(Mt4Companion PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(Mt4Companion PRIVATE cxx_std_17)
target_compile_definitions(Mt4Companion PRIVATE UNICODE _UNICODE NOMINMAX)

if(MSVC)
    target_compile_options(Mt4Companion PRIVATE /W4 /permissive- /utf-8)
endif()

target_link_libraries(Mt4Companion PRIVATE
    winmm
    advapi32
    shell32
    user32
    gdi32
    comctl32
)

# Land next to Bridge.exe (installer BridgeSource + companion sibling lookup).
add_dependencies(Mt4Companion Bridge)
set_target_properties(Mt4Companion PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
add_custom_command(TARGET Mt4Companion POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "$<TARGET_FILE:Mt4Companion>"
        "$<TARGET_FILE_DIR:Bridge>/"
    COMMENT "Copy Mt4Companion.exe next to Bridge.exe"
)

add_executable(Mt4CompanionTests
    CompanionStatusTests.cpp
    CompanionRecoveryTests.cpp
    CompanionLogonTests.cpp
    CompanionStatus.cpp
    CompanionCopy.cpp
    CompanionPorts.cpp
    CompanionRecovery.cpp
    CompanionLogon.cpp
    CompanionWinUtil.cpp
)

set_target_properties(Mt4CompanionTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

target_include_directories(Mt4CompanionTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(Mt4CompanionTests PRIVATE cxx_std_17)
target_compile_definitions(Mt4CompanionTests PRIVATE UNICODE _UNICODE NOMINMAX)
target_link_libraries(Mt4CompanionTests PRIVATE Catch2::Catch2WithMain advapi32 shell32)

if(MSVC)
    target_compile_options(Mt4CompanionTests PRIVATE /W4 /permissive- /utf-8)
endif()

add_test(NAME Mt4CompanionTests COMMAND $<TARGET_FILE:Mt4CompanionTests>)
