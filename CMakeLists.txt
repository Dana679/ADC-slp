cmake_minimum_required(VERSION 3.15)
project(adc_sensor_processor C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(adc_analyser
    main.c
    adc.c
    io.c
    stats.c
)

# stats.c uses sqrt() from the math library; on some Unix toolchains this
# must be linked explicitly with -lm.
find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
    target_link_libraries(adc_analyser PRIVATE ${MATH_LIBRARY})
endif()
