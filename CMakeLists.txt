


cmake_minimum_required(VERSION 3.10)
project(WordCountUnicode)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBZIP REQUIRED libzip)
find_package(ICU REQUIRED COMPONENTS uc i18n)

add_executable(countwords_seq src/main.cpp)

target_include_directories(countwords_seq PRIVATE ${LIBZIP_INCLUDE_DIRS} ${ICU_INCLUDE_DIRS} src/)
target_link_libraries(countwords_seq PRIVATE ${LIBZIP_LIBRARIES} ${ICU_LIBRARIES})