cmake_minimum_required(VERSION 3.24)
project(Lab_2)

set(CMAKE_C_STANDARD 99)

add_executable(Lab_2 main.c include/parsing_context.h include/image_data.h src/parser.c include/parser.h src/parsing_utils.c include/parsing_utils.h src/inflate.c include/inflate.h include/buffer.h src/buffer.c include/decoder.h src/decoder.c)

add_compile_definitions(ZLIB)

include_directories(lib)

target_link_libraries(Lab_2 z /usr/local/lib/libisa-l.a /usr/local/lib/libdeflate.a)
