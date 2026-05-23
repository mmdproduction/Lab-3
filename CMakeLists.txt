cmake_minimum_required(VERSION 3.16)
project(Lab_3 CXX)
set(CMAKE_CXX_STANDARD 20)

set(SRC 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/)


set(HEADER_DIR
    ${SRC}Exception
    ${SRC}Matrix
    &{SRC}Queue
)

set(HEADER_FILES
    ${SRC}Exception/Exception.hpp
    ${SRC}Matrix/Matrix.hpp
    &{SRC}Queue/Queue.hpp
)
)

set(TEMPLATE_FILES

)

set(SOURCE_FILES

)

set(TEST_SOURCE_FILES

)

add_subdirectory(externals/gtest)
add_subdirectory(externals/lab_2)


add_library(${PROJECT_NAME} STATIC
    ${SOURCE_FILES}
    ${HEADER_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Lab_2

)


target_include_directories(${PROJECT_NAME} PUBLIC ${HEADER_DIR})

enable_testing()


add_executable(tests
    ${TEST_SOURCE_FILES}
)

target_link_libraries(tests PRIVATE 
    ${PROJECT_NAME} 
    gtest_main
)


target_include_directories(tests PRIVATE ${HEADER_DIR})

include(GoogleTest)
gtest_discover_tests(tests)