function(add_unit_test name)
    add_executable(${name} ${name}.c)
    target_link_libraries(${name} PRIVATE simulator_8085_lib project_flags)
    add_test(NAME ${name} COMMAND ${name})

    if(MSVC AND ENABLE_SANITIZERS)
        get_filename_component(compiler_dir "${CMAKE_C_COMPILER}" DIRECTORY)
        set_tests_properties(${name} PROPERTIES ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${compiler_dir}")
    endif()
endfunction()

add_unit_test(logic_ops)
add_unit_test(util)
