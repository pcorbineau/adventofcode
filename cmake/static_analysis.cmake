find_program(CLANG_TIDY_EXE NAMES clang-tidy)
find_program(RUN_CLANG_TIDY_EXE NAMES run-clang-tidy)

set(STATIC_ANALYSIS_COMMANDS)

if(CLANG_TIDY_EXE AND RUN_CLANG_TIDY_EXE)
    # Only project sources; headers are selected by HeaderFilterRegex in .clang-tidy
    list(
        APPEND STATIC_ANALYSIS_COMMANDS
        COMMAND
        ${RUN_CLANG_TIDY_EXE}
        -clang-tidy-binary=${CLANG_TIDY_EXE}
        -p=${PROJECT_BINARY_DIR}
        -quiet
        "${PROJECT_SOURCE_DIR}/(app|libs)/"
    )
else()
    message(STATUS "clang-tidy/run-clang-tidy not found: clang-tidy analysis disabled")
endif()

if(STATIC_ANALYSIS_COMMANDS)
    add_custom_target(
        static-analysis
        ${STATIC_ANALYSIS_COMMANDS}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Running static analysis"
        VERBATIM
    )
endif()
