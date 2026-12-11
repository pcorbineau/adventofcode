# Compiler cache (ccache), used automatically when found. It speeds up rebuilds
# and is what makes the CI caches useful across runs.

# Let CMAKE_MSVC_DEBUG_INFORMATION_FORMAT choose the debug info flags (CMake 3.25+)
if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
endif()

find_program(CCACHE_EXE NAMES ccache)
if(CCACHE_EXE)
    if(MSVC)
        # /Z7 keeps the debug info in the object files, which ccache can cache
        set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT Embedded)
    endif()

    # Unless a launcher is already given (e.g. by CI)
    if(NOT CMAKE_CXX_COMPILER_LAUNCHER)
        # Sloppiness needed for ccache to cache precompiled headers and their users
        set(CMAKE_CXX_COMPILER_LAUNCHER
            ${CMAKE_COMMAND}
            -E
            env
            CCACHE_SLOPPINESS=pch_defines,time_macros,include_file_mtime,include_file_ctime
            ${CCACHE_EXE}
        )
    endif()
endif()
