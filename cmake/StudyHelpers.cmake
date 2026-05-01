# Creates an executable from a .cpp file.
# Target name is derived from the file's path relative to the project root
# (slashes replaced with __) to avoid naming conflicts across directories.
function(add_study_target SOURCE_FILE STD_VERSION)
    file(RELATIVE_PATH REL_PATH ${CMAKE_SOURCE_DIR} ${SOURCE_FILE})
    string(REPLACE "/" "__" TARGET_NAME "${REL_PATH}")
    string(REPLACE ".cpp" "" TARGET_NAME "${TARGET_NAME}")

    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_compile_options(${TARGET_NAME} PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall>
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wextra>
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wpedantic>
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
    )
    set_target_properties(${TARGET_NAME} PROPERTIES
        CXX_STANDARD ${STD_VERSION}
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
    )
endfunction()

# Returns the target name that would be generated for a given source file.
function(get_study_target_name SOURCE_FILE OUT_VAR)
    file(RELATIVE_PATH REL_PATH ${CMAKE_SOURCE_DIR} ${SOURCE_FILE})
    string(REPLACE "/" "__" T_NAME "${REL_PATH}")
    string(REPLACE ".cpp" "" T_NAME "${T_NAME}")
    set(${OUT_VAR} ${T_NAME} PARENT_SCOPE)
endfunction()

# Globs all .cpp files in the current source directory and creates one
# executable per file. CONFIGURE_DEPENDS re-triggers CMake when files are added.
# Usage:  add_all_cpp_tests(17)
macro(add_all_cpp_tests STD_VERSION)
    file(GLOB _STUDY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
    foreach(_STUDY_SOURCE ${_STUDY_SOURCES})
        add_study_target(${_STUDY_SOURCE} ${STD_VERSION})
    endforeach()
    unset(_STUDY_SOURCES)
    unset(_STUDY_SOURCE)
endmacro()
