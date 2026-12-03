add_executable(vector_add_test
    add_test.cpp
)

target_link_libraries(vector_add_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_add
    COMMAND vector_add_test
)

add_executable(vector_subtract_test
    subtract_test.cpp
)

target_link_libraries(vector_subtract_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_subtract
    COMMAND vector_subtract_test
)
