add_library(sync_primitives STATIC
    ${CMAKE_SOURCE_DIR}/src/mutex.c
    ${CMAKE_SOURCE_DIR}/src/rwlock.c
)

target_include_directories(sync_primitives PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_compile_definitions(sync_primitives PRIVATE _GNU_SOURCE)
