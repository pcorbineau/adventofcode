find_program(CLANG_FORMAT_EXE NAMES clang-format)
find_program(GERSEMI_EXE NAMES gersemi)
find_program(RUFF_EXE NAMES ruff)

file(
    GLOB_RECURSE FORMAT_CXX_SOURCES
    CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/app/*.cpp
    ${PROJECT_SOURCE_DIR}/app/*.hpp
    ${PROJECT_SOURCE_DIR}/libs/*.cpp
    ${PROJECT_SOURCE_DIR}/libs/*.hpp
)
file(
    GLOB_RECURSE FORMAT_CMAKE_SOURCES
    CONFIGURE_DEPENDS
    ${PROJECT_SOURCE_DIR}/CMakeLists.txt
    ${PROJECT_SOURCE_DIR}/app/CMakeLists.txt
    ${PROJECT_SOURCE_DIR}/libs/CMakeLists.txt
    ${PROJECT_SOURCE_DIR}/cmake/*.cmake
)
file(GLOB_RECURSE FORMAT_CMAKE_LIBS_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/libs/*/CMakeLists.txt)
list(APPEND FORMAT_CMAKE_SOURCES ${FORMAT_CMAKE_LIBS_SOURCES})

set(FORMAT_COMMANDS)
set(FORMAT_CHECK_COMMANDS)

if(CLANG_FORMAT_EXE)
    list(
        APPEND FORMAT_COMMANDS
        COMMAND
        ${CLANG_FORMAT_EXE}
        -i
        ${FORMAT_CXX_SOURCES}
    )
    list(
        APPEND FORMAT_CHECK_COMMANDS
        COMMAND
        ${CLANG_FORMAT_EXE}
        --dry-run
        --Werror
        ${FORMAT_CXX_SOURCES}
    )
else()
    message(STATUS "clang-format not found: C++ formatting disabled")
endif()

if(GERSEMI_EXE)
    list(
        APPEND FORMAT_COMMANDS
        COMMAND
        ${GERSEMI_EXE}
        -i
        ${FORMAT_CMAKE_SOURCES}
    )
    list(
        APPEND FORMAT_CHECK_COMMANDS
        COMMAND
        ${GERSEMI_EXE}
        --check
        ${FORMAT_CMAKE_SOURCES}
    )
else()
    message(STATUS "gersemi not found: CMake formatting disabled")
endif()

if(RUFF_EXE)
    list(
        APPEND FORMAT_COMMANDS
        COMMAND
        ${RUFF_EXE}
        format
        ${PROJECT_SOURCE_DIR}/scripts
    )
    list(
        APPEND FORMAT_CHECK_COMMANDS
        COMMAND
        ${RUFF_EXE}
        format
        --check
        ${PROJECT_SOURCE_DIR}/scripts
    )
else()
    message(STATUS "ruff not found: Python formatting disabled")
endif()

if(FORMAT_COMMANDS)
    add_custom_target(
        format
        ${FORMAT_COMMANDS}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Formatting sources"
        VERBATIM
    )
    add_custom_target(
        format-check
        ${FORMAT_CHECK_COMMANDS}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Checking source formatting"
        VERBATIM
    )
endif()
