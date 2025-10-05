cmake_minimum_required(VERSION 3.10)
project(image_upscale)
set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

include_directories(${ImageMagick_INCLUDE_DIRS} "/usr/local/Cellar/imagemagick/7.1.2-3_1/include/ImageMagick-7")
find_package(ImageMagick COMPONENTS Magick++ REQUIRED)

add_executable(image_upscale main.cpp)

target_link_libraries(image_upscale ${OpenCV_LIBS} ${ImageMagick_LIBRARIES})

target_compile_definitions(image_upscale PRIVATE MAGICKCORE_HDRI_ENABLE=1 MAGICKCORE_QUANTUM_DEPTH=16)
target_compile_options(image_upscale PRIVATE ${ImageMagick_CFLAGS_OTHER})