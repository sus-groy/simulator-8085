add_executable(logic_ops logic_ops.c)
target_link_libraries(logic_ops PRIVATE simulator_8085_lib project_flags)
add_test(NAME logic_ops COMMAND logic_ops)
