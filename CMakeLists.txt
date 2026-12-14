cmake_minimum_required(VERSION 3.23)

project(basic-math)

add_library(basic-math INTERFACE)

target_include_directories(basic-math INTERFACE include)

if (PROJECT_IS_TOP_LEVEL)
    find_program(CLANG_FORMAT_EXE clang-format)

    if(CLANG_FORMAT_EXE)
        message(STATUS "Found clang-format at ${CLANG_FORMAT_EXE}")

        file(GLOB_RECURSE BASIC_MATH_SOURCES include/*.h)
        
        add_custom_target(
            clang-format 
            COMMENT "Formatting files with clang-format..." 
            COMMAND ${CLANG_FORMAT_EXE} --style=file -i ${BASIC_MATH_SOURCES}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        )
    else() 
        message(WARNING "clang-format not found") 
    endif()
endif()