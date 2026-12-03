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

add_executable(vector_scale_test
    scale_test.cpp
)

target_link_libraries(vector_scale_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_scale
    COMMAND vector_scale_test
)

add_executable(vector_dot_test
    dot_test.cpp
)

target_link_libraries(vector_dot_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_dot
    COMMAND vector_dot_test
)

add_executable(vector_cross_test
    cross_test.cpp
)

target_link_libraries(vector_cross_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_cross
    COMMAND vector_cross_test
)

add_executable(vector_magnitude_test
    magnitude_test.cpp
)

target_link_libraries(vector_magnitude_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_magnitude
    COMMAND vector_magnitude_test
)

add_executable(vector_normalize_test
    normalize_test.cpp
)

target_link_libraries(vector_normalize_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_normalize
    COMMAND vector_normalize_test
)

add_executable(vector_distance_test
    distance_test.cpp
)

target_link_libraries(vector_distance_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_distance
    COMMAND vector_distance_test
)

add_executable(vector_angle_test
    angle_test.cpp
)

target_link_libraries(vector_angle_test PRIVATE
    Hurtip::Vector
)

add_test(
    NAME vector_angle
    COMMAND vector_angle_test
)
