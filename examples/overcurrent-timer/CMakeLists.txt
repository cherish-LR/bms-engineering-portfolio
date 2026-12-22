cmake_minimum_required(VERSION 3.16)
project(bms_overcurrent_timer LANGUAGES C)

add_executable(test_overcurrent_timer
    overcurrent_timer.c
    test_overcurrent_timer.c
)
set_target_properties(test_overcurrent_timer PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)
if(MSVC)
    target_compile_options(test_overcurrent_timer PRIVATE /W4)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_overcurrent_timer PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME overcurrent_timer COMMAND test_overcurrent_timer)
