CMAKE_MINIMUM_REQUIRED(VERSION 4.0.0)
project(csci-221-raytracer)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)

set(comp_flags "-Wall -Werror -Wextra -pedantic")
set(link_flags "")
set(CMAKE_C_FLAGS ${comp_flags})
set(CMAKE_CXX_FLAGS ${comp_flags})
set(CMAKE_C_LINK_FLAGS ${link_flags})
set(CMAKE_CXX_LINK_FLAGS ${link_flags})

add_library(
        raytracer
        src/vector.cpp src/vector.hpp
        src/shape.cpp src/shape.hpp
        src/ray.cpp src/ray.hpp
        src/colorv2.cpp src/colorv2.hpp
        src/camera.cpp src/camera.hpp
        src/scene.cpp src/scene.hpp
        src/png/png.cpp src/png/png.hpp
        src/png/crc32.cpp src/png/crc32.hpp
        src/png/adler32.cpp src/png/adler32.hpp
        src/png/zlib_deflate.cpp src/png/zlib_deflate.hpp
)

add_executable(main main.cpp)
target_link_libraries(main raytracer)

add_executable(default_scene default_scene.cpp)
target_link_libraries(default_scene raytracer)

add_executable(test_png test_png.cpp)
target_link_libraries(test_png raytracer)
