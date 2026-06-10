cmake_policy(SET CMP0048 NEW)


project(libpal VERSION 0.2 LANGUAGES CXX)

cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 20)
#set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Flags TSan (Clang/GCC); añade -g para stacks útiles
#add_compile_options(-fsanitize=thread -fno-omit-frame-pointer -g -O1)
#add_link_options(-fsanitize=thread)

#add_compile_options(-O0 -g -lineinfo)
add_compile_options(-O3   -std=c++2a)

include(cmake/dependencies.cmake)
include(CPack)
include(GNUInstallDirs)

add_subdirectory(src/pal)
add_subdirectory(tests)

add_subdirectory(paltool)

