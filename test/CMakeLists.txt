find_package(PkgConfig REQUIRED)
pkg_check_modules(CMOCKA REQUIRED cmocka)

add_executable(test_mutex test_mutex.c)
target_include_directories(test_mutex PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMOCKA_INCLUDE_DIRS})
target_link_libraries(test_mutex PRIVATE sync_primitives pthread ${CMOCKA_LIBRARIES})
add_test(NAME test_mutex COMMAND test_mutex)

add_executable(test_rwlock test_rwlock.c)
target_include_directories(test_rwlock PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMOCKA_INCLUDE_DIRS})
target_link_libraries(test_rwlock PRIVATE sync_primitives pthread ${CMOCKA_LIBRARIES})
add_test(NAME test_rwlock COMMAND test_rwlock)
