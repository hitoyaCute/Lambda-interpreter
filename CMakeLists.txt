cmake_minimum_required(VERSION 3.28)

project(lambda LANGUAGES C)                                  # set the project name and specify that it uses C++
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)  # set output directory for the executable
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)       # build static libraries by default

# export compile info
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# template
# will be populated by the script to add all cpp files
add_executable(${PROJECT_NAME}
    ./src/lambda/tokenizer.c
    ./src/lambda/expr.c
    ./src/main.c
    ./lib/string_builder/StringBuilder.c)



# set debug symbols and optimization level with warnings and c++20 standard
target_compile_options(${PROJECT_NAME} PRIVATE -g -O0 -Wall -fsanitize=address)
target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address)

# include headers sources
target_include_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/lib")
