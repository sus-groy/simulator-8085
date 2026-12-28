cmake_minimum_required(VERSION 3.21)
project(simulator_8085 VERSION 0.1 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF) # Pure C11, no extensions

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find the system's official threading library configurations
# May not be required in the future, we can remove it later if redundant
find_package(Threads REQUIRED)

add_library(project_flags INTERFACE)
# keeping this here regardless of whoever uses
if(MSVC)
    # Disable the RTC1 lib which CMake hooks to debug builds for ASan to work
    string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")

    target_compile_options(project_flags INTERFACE
        /W4 /WX /permissive-
        "$<$<CONFIG:Debug>:/fsanitize=address>"
    )

    # ASan requires incremental linking disabled too
    target_link_options(project_flags INTERFACE
        "$<$<CONFIG:Debug>:/INCREMENTAL:NO>"
    )

    # And this apparently prevents MSVC generating an error if "unsafe" functions are used
    target_compile_definitions(project_flags INTERFACE _CRT_SECURE_NO_WARNINGS)
else()
    set(SANITIZERS -fsanitize=address,undefined)

    target_compile_options(project_flags INTERFACE
        -Wall -Wextra -Wpedantic -Werror
        "$<$<CONFIG:Debug>:-Og;-g3;${SANITIZERS}>"
    )

    target_link_options(project_flags INTERFACE
        "$<$<CONFIG:Debug>:${SANITIZERS}>"
    )
endif()

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
list(REMOVE_ITEM LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

add_library(simulator_8085_lib STATIC ${LIB_SOURCES})
target_include_directories(simulator_8085_lib PUBLIC include)
target_link_libraries(simulator_8085_lib PRIVATE project_flags Threads::Threads)

add_executable(simulator_8085 src/main.c)
target_link_libraries(simulator_8085 PRIVATE project_flags simulator_8085_lib)

include(CTest)
if (BUILD_TESTING)
    add_subdirectory(test)
endif()
