add_executable(example_app main.c)
target_include_directories(example_app PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(example_app PRIVATE sync_primitives pthread)
