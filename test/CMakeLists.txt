add_executable(logic_ops logic_ops.c)
add_executable(util util.c)

target_link_libraries(logic_ops PRIVATE simulator_8085_lib project_flags)
target_link_libraries(util PRIVATE simulator_8085_lib project_flags)

add_test(NAME logic_ops COMMAND logic_ops)
add_test(NAME util COMMAND util)