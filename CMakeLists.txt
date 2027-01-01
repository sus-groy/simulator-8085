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

set(SAN_ON "$<AND:$<CONFIG:Debug>,$<BOOL:${ENABLE_SANITIZERS}>>")
# keeping this here regardless of whoever uses
if(MSVC)
    # Disable the RTC1 lib which CMake hooks to debug builds for ASan to work
    if (ENABLE_SANITIZERS)
        string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
    endif()

    target_compile_options(project_flags INTERFACE
        /W4 /WX /permissive-
        "$<${SAN_ON}:/fsanitize=address>"
    )

    # ASan requires incremental linking disabled too
    target_link_options(project_flags INTERFACE
        "$<${SAN_ON}:/INCREMENTAL:NO>"
    )

    # And this apparently prevents MSVC generating an error if "unsafe" functions are used
    target_compile_definitions(project_flags INTERFACE _CRT_SECURE_NO_WARNINGS)
else()
    set(SANITIZERS -fsanitize=address,undefined)
    target_compile_options(project_flags INTERFACE
        -Wall -Wextra -Werror
        "$<$<CONFIG:Debug>:-O0;-g3>"
        "$<${SAN_ON}:${SANITIZERS}>"
    )

    target_link_options(project_flags INTERFACE
        "$<${SAN_ON}:${SANITIZERS}>"
    )
endif()

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
list(REMOVE_ITEM LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.c")

add_library(simulator_8085_lib STATIC ${LIB_SOURCES})
target_include_directories(simulator_8085_lib PUBLIC include)
target_link_libraries(simulator_8085_lib PRIVATE project_flags Threads::Threads)

add_executable(simulator_8085 src/main.c)
target_link_libraries(simulator_8085 PRIVATE project_flags simulator_8085_lib)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    include(CTest)
    add_subdirectory(test)
endif()
