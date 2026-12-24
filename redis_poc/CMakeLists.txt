cmake_minimum_required(VERSION 3.18)
project(redis_poc LANGUAGES CXX)

find_path(HIREDIS_INCLUDE_DIR hiredis/hiredis.h REQUIRED)
find_library(HIREDIS_LIBRARY NAMES hiredis REQUIRED)

add_executable(redis_poc redis_poc.cpp)
target_compile_features(redis_poc PRIVATE cxx_std_17)
target_include_directories(redis_poc PRIVATE ${HIREDIS_INCLUDE_DIR})
target_link_libraries(redis_poc PRIVATE ${HIREDIS_LIBRARY})
