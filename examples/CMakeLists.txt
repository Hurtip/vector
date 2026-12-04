add_executable(vector_basic_example
    basic.cpp
)

target_link_libraries(vector_basic_example PRIVATE
    Hurtip::Vector
)

add_executable(vector_geometry_example
    geometry.cpp
)

target_link_libraries(vector_geometry_example PRIVATE
    Hurtip::Vector
)

add_executable(vector_numerical_example
    numerical.cpp
)

target_link_libraries(vector_numerical_example PRIVATE
    Hurtip::Vector
)
